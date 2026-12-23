#!/usr/bin/env python3
import os, struct, sys, lz4.block

def process_file(path, force=False):
    d = open(path, 'rb').read()
    if not d.startswith(b'UnityFS\0'):
        return 'skip-not-unityfs', len(d), len(d)
    p = 8
    ver = struct.unpack_from('>I', d, p)[0]; p += 4
    e = d.index(b'\0', p); p = e + 1
    e = d.index(b'\0', p); p = e + 1
    size_off = p
    total_size = struct.unpack_from('>q', d, p)[0]; p += 8
    cbi_off = p
    cbi, ubi, flags = struct.unpack_from('>III', d, p); p += 12
    hdr_end = p
    hdr_align = (hdr_end + 15) // 16 * 16
    ctype = flags & 0x3f
    if ctype not in (0, 2, 3):
        return 'other-compression-%d' % ctype, len(d), len(d)
    at_end = bool(flags & 0x80)
    bi_off = (len(d) - cbi) if at_end else hdr_align
    raw_bi = d[bi_off:bi_off + cbi]
    bi = raw_bi if ctype == 0 else lz4.block.decompress(raw_bi, uncompressed_size=ubi)
    nb = struct.unpack_from('>i', bi, 16)[0]
    q = 20
    blocks = []
    for i in range(nb):
        us, cs, fl = struct.unpack_from('>IIH', bi, q); q += 10
        blocks.append((us, cs, fl))
    nodes_start = q
    # data starts right after header if blocksInfo at end, else after blocksInfo
    pos = hdr_align if at_end else (bi_off + cbi)
    raw_all = bytearray()
    for us, cs, fl in blocks:
        raw = d[pos:pos + cs]; pos += cs
        bctype = fl & 0x3f
        if bctype == 0:
            ub = raw
        elif bctype in (2, 3):
            ub = lz4.block.decompress(raw, uncompressed_size=us)
        else:
            raise Exception('block ctype %d' % bctype)
        if len(ub) != us:
            raise Exception('block size mismatch %d %d' % (len(ub), us))
        raw_all += ub
    # parse nodes from blocksInfo (after block table)
    qn = nodes_start
    nc = struct.unpack_from('>i', bi, qn)[0]; qn += 4
    nodes = []
    for _ in range(nc):
        no, ns, nfl = struct.unpack_from('>qqI', bi, qn); qn += 20
        e = bi.index(b'\0', qn); nm = bi[qn:e].decode('latin1'); qn = e + 1
        nodes.append((no, ns, nfl, nm))
    patched_tp = 0
    for no, ns, nfl, nm in nodes:
        if nfl != 4 or no + 24 > len(raw_all):
            continue
        try:
            meta_sz, f_size, ver, data_off = struct.unpack_from('>IIII', raw_all, no)
            if not (5 <= ver <= 30) or meta_sz == 0 or f_size == 0:
                continue
            endian = raw_all[no + 16]
            if endian not in (0, 1):
                continue
            qq = no + 20
            ze = raw_all.index(b'\0', qq, min(len(raw_all), qq + 64))
            tp_off = ze + 1
            fmt = '<i' if endian == 0 else '>i'
            tp = struct.unpack_from(fmt, raw_all, tp_off)[0]
            if tp == 38:
                struct.pack_into(fmt, raw_all, tp_off, 13)
                patched_tp += 1
        except Exception:
            pass
    out_data = bytearray()
    new_blocks = []
    BMAX = 131072
    for off in range(0, len(raw_all), BMAX):
        chunk = bytes(raw_all[off:off+BMAX])
        comp = lz4.block.compress(chunk, store_size=False, mode='default')
        out_data += comp
        new_blocks.append((len(chunk), len(comp), 3))
    data_end = bi_off if at_end else len(d)
    if pos != data_end:
        tail = d[pos:data_end]
        if any(tail):
            raise Exception('unexpected trailing data %d bytes, pos=%d end=%d' % (len(tail), pos, data_end))
    new_bi = bytearray()
    new_bi += bi[:16]
    new_bi += struct.pack('>i', len(new_blocks))
    for us, cs, fl in new_blocks:
        new_bi += struct.pack('>IIH', us, cs, fl)
    new_bi += bi[nodes_start:]
    new_bi_comp = lz4.block.compress(bytes(new_bi), store_size=False, mode='default')
    new_cbi = len(new_bi_comp); new_ubi = len(new_bi)
    new_flags = (flags & ~0x3f & ~0x80) | 3
    new_size = hdr_align + new_cbi + len(out_data)
    hdr = bytearray(d[:hdr_end])
    struct.pack_into('>q', hdr, size_off, new_size)
    struct.pack_into('>III', hdr, cbi_off, new_cbi, new_ubi, new_flags)
    out = bytes(hdr) + b'\x00' * (hdr_align - hdr_end) + new_bi_comp + bytes(out_data)
    assert len(out) == new_size
    open(path, 'wb').write(out)
    return ('converted-tp%d' % patched_tp), len(d), len(out)

if __name__ == '__main__':
    root = sys.argv[1]
    stats = {}; tot_in = tot_out = 0; n = 0
    for r, ds, fs in os.walk(root):
        for f in fs:
            p = os.path.join(r, f)
            try:
                res, a, b = process_file(p)
            except Exception as e:
                print('ERR', p, e, flush=True); res, a, b = 'error', 0, 0
            stats[res] = stats.get(res, 0) + 1
            tot_in += a; tot_out += b; n += 1
            if n % 300 == 0:
                print('progress', n, stats, round(tot_in/1e6), '->', round(tot_out/1e6), flush=True)
    print('DONE', stats, 'in MB', tot_in/1e6, 'out MB', tot_out/1e6)
