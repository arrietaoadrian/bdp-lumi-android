#!/usr/bin/env python3
import struct, sys, zipfile
SRC_APK, DST_XML = sys.argv[1], sys.argv[2]
NEW_STRINGS = [
    ('android.permission.VIBRATE', None),
    ('android.permission.LIGHTS', None),
    ('uses-feature', None),
    ('android.hardware.gamepad', None),
    ('required', 0x0101028e),
]

def parse_string_pool(data, off):
    typ, hsz, size = struct.unpack_from('<HHI', data, off)
    assert typ == 0x0001 and hsz >= 28
    sc, styc, flags, strings_start, styles_start = struct.unpack_from('<IIIII', data, off + 8)
    offsets = struct.unpack_from('<%dI' % sc, data, off + hsz)
    data_base = off + strings_start
    strings = []
    for o in offsets:
        p = data_base + o
        if flags & 0x100:
            n = struct.unpack_from('<H', data, p)[0]; p += 2
            if n & 0x8000:
                n = ((n & 0x7fff) << 16) | struct.unpack_from('<H', data, p)[0]; p += 2
            b0 = data[p]; p += 1
            if b0 & 0x80:
                blen = ((b0 & 0x7f) << 8) | data[p]; p += 1
            else:
                blen = b0
            s = data[p:p + blen].decode('utf-8'); p += blen
            assert data[p] == 0
        else:
            n = struct.unpack_from('<H', data, p)[0]; p += 2
            if n & 0x8000:
                n = ((n & 0x7fff) << 16) | struct.unpack_from('<H', data, p)[0]; p += 2
            s = data[p:p + n * 2].decode('utf-16-le'); p += n * 2
            assert data[p:p + 2] == b'\x00\x00'
        strings.append(s)
    return {'typ': typ, 'hsz': hsz, 'size': size, 'sc': sc, 'styc': styc,
            'flags': flags, 'strings': strings}

def encode_string(s, utf8):
    b = s.encode('utf-8' if utf8 else 'utf-16-le')
    if utf8:
        assert len(s) <= 0x7fff and len(b) < 0x80, s
        return struct.pack('<HB', len(s), len(b)) + b + b'\x00'
    return struct.pack('<H', len(s)) + b + b'\x00\x00'

def build_pool(sp, strings):
    area = bytearray(); offsets = []
    for s in strings:
        offsets.append(len(area)); area += encode_string(s, sp['flags'] & 0x100)
    while len(area) % 4: area += b'\x00'
    sc = len(strings); hsz = sp['hsz']; strings_start = hsz + 4 * sc; total = strings_start + len(area)
    out = bytearray()
    out += struct.pack('<HHI', 0x0001, hsz, total)
    out += struct.pack('<IIIII', sc, 0, sp['flags'], strings_start, 0)
    out += struct.pack('<%dI' % sc, *offsets); out += area
    return bytes(out)

def parse_attr(data, p):
    ns, name, raw, tsize, res0, dtype, val = struct.unpack_from('<IIIHBBI', data, p)
    return {'ns': ns, 'name': name, 'raw': raw, 'tsize': tsize, 'res0': res0, 'dtype': dtype, 'val': val}
def build_attr(a):
    return struct.pack('<IIIHBBI', a['ns'], a['name'], a['raw'], a['tsize'], a['res0'], a['dtype'], a['val'])

def main():
    with zipfile.ZipFile(SRC_APK) as z: xml = z.read('AndroidManifest.xml')
    typ, hsz, total = struct.unpack_from('<HHI', xml, 0)
    assert typ == 0x0003 and hsz == 8 and total == len(xml)
    sp = parse_string_pool(xml, 8)
    p = 8 + sp['size']
    rtyp, rhsz, rsize = struct.unpack_from('<HHI', xml, p)
    assert rtyp == 0x0180 and rhsz == 8
    n_res = (rsize - rhsz) // 4
    resmap = list(struct.unpack_from('<%dI' % n_res, xml, p + rhsz))
    p += rsize
    chunks = []
    while p < len(xml):
        ctyp, chsz, csize = struct.unpack_from('<HHI', xml, p)
        if ctyp == 0x0102:
            line, comment = struct.unpack_from('<II', xml, p + 8)
            ns, name, attr_start, attr_size, attr_count, id_idx, class_idx, style_idx = struct.unpack_from('<IIHHHHHH', xml, p + 16)
            base = p + 16 + attr_start
            attrs = [parse_attr(xml, base + i * 20) for i in range(attr_count)]
            chunks.append(('start', {'line': line, 'comment': comment, 'ns': ns, 'name': name,
                                     'attr_start': attr_start, 'attr_size': attr_size, 'attrs': attrs,
                                     'id_idx': id_idx, 'class_idx': class_idx, 'style_idx': style_idx}))
        elif ctyp == 0x0103:
            line, comment = struct.unpack_from('<II', xml, p + 8)
            ns, name = struct.unpack_from('<II', xml, p + 16)
            chunks.append(('end', {'line': line, 'comment': comment, 'ns': ns, 'name': name}))
        else:
            chunks.append(('other', xml[p:p + csize]))
        p += csize
    assert p == len(xml)

    strings = list(sp['strings']); new_res = list(resmap)
    for s, rid in NEW_STRINGS:
        if s in strings:
            idx = strings.index(s)
            if rid is not None and idx < len(new_res): new_res[idx] = rid
        else:
            strings.append(s)
    def si(s): return strings.index(s)
    android_ns = si('http://schemas.android.com/apk/res/android')
    name_si = si('name'); required_si = si('required')
    manifest_si = si('manifest'); app_si = si('application')
    uses_perm_si = si('uses-permission'); uses_feat_si = si('uses-feature')
    gamepad_si = si('android.hardware.gamepad')

    pool_raw = build_pool(sp, strings)
    resmap_raw = struct.pack('<HHI', 0x0180, 8, 8 + 4 * len(new_res)) + struct.pack('<%dI' % len(new_res), *new_res)

    manifest_end_idx = None; depth = 0
    for i, (kind, obj) in enumerate(chunks):
        if kind == 'start': depth += 1
        elif kind == 'end':
            if depth == 1 and obj['name'] == manifest_si: manifest_end_idx = i
            depth -= 1
    assert manifest_end_idx is not None

    def make_perm(perm_si):
        attr = {'ns': android_ns, 'name': name_si, 'raw': perm_si, 'tsize': 8, 'res0': 0, 'dtype': 0x03, 'val': perm_si}
        se = bytearray()
        se += struct.pack('<HHI', 0x0102, 16, 0)
        se += struct.pack('<II', 1, 0xffffffff)
        se += struct.pack('<IIHHHHHH', 0xffffffff, uses_perm_si, 20, 20, 1, 0, 0, 0)
        se += build_attr(attr)
        struct.pack_into('<I', se, 4, len(se))
        en = struct.pack('<HHIIIII', 0x0103, 16, 24, 1, 0xffffffff, 0xffffffff, uses_perm_si)
        return bytes(se) + en

    def make_feature():
        attrs = [
            {'ns': android_ns, 'name': name_si, 'raw': gamepad_si, 'tsize': 8, 'res0': 0, 'dtype': 0x03, 'val': gamepad_si},
            {'ns': android_ns, 'name': required_si, 'raw': 0xffffffff, 'tsize': 8, 'res0': 0, 'dtype': 0x12, 'val': 0},
        ]
        se = bytearray()
        se += struct.pack('<HHI', 0x0102, 16, 0)
        se += struct.pack('<II', 1, 0xffffffff)
        se += struct.pack('<IIHHHHHH', 0xffffffff, uses_feat_si, 20, 20, len(attrs), 0, 0, 0)
        for a in attrs: se += build_attr(a)
        struct.pack_into('<I', se, 4, len(se))
        en = struct.pack('<HHIIIII', 0x0103, 16, 24, 1, 0xffffffff, 0xffffffff, uses_feat_si)
        return bytes(se) + en

    extra_raw = make_perm(si('android.permission.VIBRATE')) + make_perm(si('android.permission.LIGHTS')) + make_feature()

    out_chunks = []
    for i, (kind, obj) in enumerate(chunks):
        if i == manifest_end_idx: out_chunks.append(extra_raw)
        if kind == 'start':
            raw = bytearray()
            raw += struct.pack('<HHI', 0x0102, 16, 0)
            raw += struct.pack('<II', obj['line'], obj['comment'])
            raw += struct.pack('<IIHHHHHH', obj['ns'], obj['name'], obj['attr_start'], obj['attr_size'], len(obj['attrs']),
                               obj['id_idx'], obj['class_idx'], obj['style_idx'])
            for at in obj['attrs']: raw += build_attr(at)
            struct.pack_into('<I', raw, 4, len(raw)); out_chunks.append(bytes(raw))
        elif kind == 'end':
            out_chunks.append(struct.pack('<HHIIIII', 0x0103, 16, 24, obj['line'], obj['comment'], obj['ns'], obj['name']))
        else:
            out_chunks.append(obj)
    body = b''.join(out_chunks)
    out = struct.pack('<HHI', 0x0003, 8, 8 + len(pool_raw) + len(resmap_raw) + len(body)) + pool_raw + resmap_raw + body
    open(DST_XML, 'wb').write(out)
    print('OK manifest', len(xml), '->', len(out))

main()
