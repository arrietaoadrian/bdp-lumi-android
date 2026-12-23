#!/usr/bin/env python3
"""Anade permisos Bluetooth al AndroidManifest.xml binario de Hades."""

import struct, sys, zipfile

SRC_XML = 'AndroidManifest_patched.xml'
DST_XML = 'AndroidManifest_bt.xml'
NEW_PERMS = [
    'android.permission.BLUETOOTH',
    'android.permission.BLUETOOTH_ADMIN',
    'android.permission.BLUETOOTH_CONNECT',
]


def parse_string_pool(data, off):
    typ, hsz, size = struct.unpack_from('<HHI', data, off)
    assert typ == 0x0001 and hsz >= 28, (hex(typ), hsz)
    sc, styc, flags, strings_start, styles_start = struct.unpack_from('<IIIII', data, off + 8)
    offsets = list(struct.unpack_from('<%dI' % sc, data, off + hsz))
    style_offsets = list(struct.unpack_from('<%dI' % styc, data, off + hsz + 4 * sc)) if styc else []
    data_base = off + strings_start
    def decode_str(p):
        if flags & 0x100:  # UTF-8
            start = p
            n = struct.unpack_from('<H', data, p)[0]; p += 2
            if n & 0x8000:
                n = ((n & 0x7fff) << 16) | struct.unpack_from('<H', data, p)[0]; p += 2
            b0 = data[p]; p += 1
            if b0 & 0x80:
                blen = ((b0 & 0x7f) << 8) | data[p]; p += 1
            else:
                blen = b0
            s = data[p:p + blen].decode('utf-8')
            assert data[p + blen] == 0
            return s
        else:  # UTF-16LE
            n = struct.unpack_from('<H', data, p)[0]; p += 2
            if n & 0x8000:
                n = ((n & 0x7fff) << 16) | struct.unpack_from('<H', data, p)[0]; p += 2
            s = data[p:p + n * 2].decode('utf-16-le')
            assert data[p + n * 2:p + n * 2 + 2] == b'\x00\x00'
            return s
    strings = [decode_str(data_base + o) for o in offsets]
    strings_end = data_base + (styles_start - strings_start if styc else 0)
    if not styc:
        # el area de strings llega hasta el final del chunk; el padding final se reconstruye
        strings_end = off + size
    strings_area = data[data_base:strings_end]
    styles_area = data[off + styles_start:off + size] if styc else b''
    return {'typ': typ, 'hsz': hsz, 'size': size, 'sc': sc, 'styc': styc,
            'flags': flags, 'strings_start': strings_start, 'styles_start': styles_start,
            'style_offsets': style_offsets, 'strings': strings, 'styles_area': styles_area}


def encode_utf8(s):
    b = s.encode('utf-8')
    if len(s) > 0x7fff or len(b) > 0x7f:
        raise ValueError('cadena no soportada: ' + s)
    return struct.pack('<HB', len(s), len(b)) + b + b'\x00'


def encode_utf16(s):
    b = s.encode('utf-16-le')
    return struct.pack('<H', len(s)) + b + b'\x00\x00'


def build_string_pool(sp):
    strings = list(sp['strings'])
    for s in NEW_PERMS:
        if s not in strings:
            strings.append(s)
    area = bytearray()
    offsets = []
    for s in strings:
        offsets.append(len(area))
        area += encode_utf8(s) if (sp['flags'] & 0x100) else encode_utf16(s)
    while len(area) % 4:
        area += b'\x00'
    sc = len(strings)
    hsz = sp['hsz']
    strings_start = hsz + 4 * sc + 4 * sp['styc']
    styles_start = (strings_start + len(area)) if sp['styc'] else 0
    total = strings_start + len(area) + len(sp['styles_area'])
    out = bytearray()
    out += struct.pack('<HHI', 0x0001, hsz, total)
    out += struct.pack('<IIIII', sc, sp['styc'], sp['flags'], strings_start, styles_start)
    out += struct.pack('<%dI' % sc, *offsets)
    if sp['styc']:
        out += struct.pack('<%dI' % sp['styc'], *sp['style_offsets'])
    out += area + sp['styles_area']
    assert len(out) == total, (len(out), total)
    return bytes(out), strings


def parse_attr(data, p):
    ns, name, raw, tsize, res0, dtype, val = struct.unpack_from('<IIIHBBI', data, p)
    return {'ns': ns, 'name': name, 'raw': raw, 'tsize': tsize, 'res0': res0,
            'dtype': dtype, 'val': val}


def build_attr(a):
    return struct.pack('<IIIHBBI', a['ns'], a['name'], a['raw'], a['tsize'],
                       a['res0'], a['dtype'], a['val'])


def main():
    with open(SRC_XML, 'rb') as f:
        xml = f.read()
    typ, hsz, total = struct.unpack_from('<HHI', xml, 0)
    assert typ == 0x0003 and hsz == 8 and total == len(xml)
    p = 8
    sp = parse_string_pool(xml, p)
    p += sp['size']
    assert struct.unpack_from('<H', xml, p)[0] == 0x0180
    rtyp, rhsz, rsize = struct.unpack_from('<HHI', xml, p)
    resmap_raw = xml[p:p + rsize]
    p += rsize
    chunks = []
    while p < len(xml):
        ctyp, chsz, csize = struct.unpack_from('<HHI', xml, p)
        if ctyp == 0x0102:
            line, comment = struct.unpack_from('<II', xml, p + 8)
            ns, name, attr_start, attr_size, attr_count, id_idx, class_idx, style_idx = \
                struct.unpack_from('<IIHHHHHH', xml, p + 16)
            assert attr_size == 20
            base = p + 16 + attr_start
            attrs = [parse_attr(xml, base + i * 20) for i in range(attr_count)]
            chunks.append(('start', {'line': line, 'comment': comment, 'ns': ns, 'name': name,
                                     'attr_start': attr_start, 'attr_size': attr_size,
                                     'attrs': attrs, 'id_idx': id_idx,
                                     'class_idx': class_idx, 'style_idx': style_idx}))
        elif ctyp == 0x0103:
            line, comment = struct.unpack_from('<II', xml, p + 8)
            ns, name = struct.unpack_from('<II', xml, p + 16)
            chunks.append(('end', {'line': line, 'comment': comment, 'ns': ns, 'name': name}))
        else:
            chunks.append(('other', xml[p:p + csize]))
        p += csize
    assert p == len(xml)

    old_strings = sp['strings']
    def sidx(s):
        return old_strings.index(s)
    android_ns = sidx('http://schemas.android.com/apk/res/android')
    name_si = sidx('name')
    manifest_si = sidx('manifest')
    uses_perm_si = sidx('uses-permission')
    assert struct.unpack_from('<I', resmap_raw, rhsz + name_si * 4)[0] == 0x01010003

    pool_raw, all_strings = build_string_pool(sp)
    def new_sidx(s):
        return all_strings.index(s)

    # Insertar los uses-permission al final del elemento <manifest> (antes de su </manifest>).
    insert_at = None
    depth = 0
    for i, (kind, obj) in enumerate(chunks):
        if kind == 'start':
            depth += 1
        elif kind == 'end':
            if depth == 1 and obj['name'] == manifest_si:
                insert_at = i
                break
            depth -= 1
    assert insert_at is not None, 'no se encontro </manifest>'

    out_chunks = []
    for i, (kind, obj) in enumerate(chunks):
        if i == insert_at:
            for perm in NEW_PERMS:
                pi = new_sidx(perm)
                attr = {'ns': android_ns, 'name': name_si, 'raw': pi, 'tsize': 8,
                        'res0': 0, 'dtype': 0x03, 'val': pi}
                start = bytearray()
                start += struct.pack('<HHI', 0x0102, 16, 0)
                start += struct.pack('<II', 1, 0xffffffff)
                start += struct.pack('<IIHHHHHH', 0xffffffff, uses_perm_si, 20, 20, 1, 0, 0, 0)
                start += build_attr(attr)
                struct.pack_into('<I', start, 4, len(start))
                out_chunks.append(bytes(start))
                end = struct.pack('<HHIIIII', 0x0103, 16, 24, 1, 0xffffffff, 0xffffffff, uses_perm_si)
                out_chunks.append(end)
        if kind == 'start':
            raw = bytearray()
            raw += struct.pack('<HHI', 0x0102, 16, 0)
            raw += struct.pack('<II', obj['line'], obj['comment'])
            raw += struct.pack('<IIHHHHHH', obj['ns'], obj['name'], obj['attr_start'],
                               obj['attr_size'], len(obj['attrs']), obj['id_idx'],
                               obj['class_idx'], obj['style_idx'])
            for at in obj['attrs']:
                raw += build_attr(at)
            struct.pack_into('<I', raw, 4, len(raw))
            out_chunks.append(bytes(raw))
        elif kind == 'end':
            out_chunks.append(struct.pack('<HHIIIII', 0x0103, 16, 24, obj['line'],
                                          obj['comment'], obj['ns'], obj['name']))
        else:
            out_chunks.append(obj)

    body = b''.join(out_chunks)
    out = struct.pack('<HHI', 0x0003, 8, 8 + len(pool_raw) + len(resmap_raw) + len(body)) + \
          pool_raw + resmap_raw + body
    with open(DST_XML, 'wb') as f:
        f.write(out)
    print('OK manifest %d -> %d bytes, strings %d -> %d, insert_at chunk %d' %
          (len(xml), len(out), len(old_strings), len(all_strings), insert_at))


if __name__ == '__main__':
    main()
