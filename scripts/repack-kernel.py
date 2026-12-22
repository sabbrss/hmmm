#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
import sys, zipfile, pathlib, re
base, kernel, output = sys.argv[1:]
entry = 'lib/arm64-v8a/libikernel.so'
revision = b'84de598348e94b9dc246fa59b4b42888b4da8d51'
new = pathlib.Path(kernel).read_bytes()
assert new[:4] == b'\x7fELF' and new[4:6] == b'\x02\x01' and int.from_bytes(new[18:20], 'little') == 183, 'Expected ARM64 ELF'
with zipfile.ZipFile(base) as src, zipfile.ZipFile(output, 'w') as dst:
    assert src.read('assets/revision.txt').strip() == revision
    assert entry in src.namelist()
    for item in src.infolist():
        if re.fullmatch(r'META-INF/(?:MANIFEST\.MF|[^/]+\.(?:SF|RSA|DSA|EC))', item.filename, re.I):
            continue
        dst.writestr(item, new if item.filename == entry else src.read(item))
with zipfile.ZipFile(base) as src, zipfile.ZipFile(output) as dst:
    assert dst.testzip() is None
    assert dst.read(entry) == new
    for name in dst.namelist():
        if name != entry:
            assert dst.read(name) == src.read(name), name
print('Verified all retained entries byte-for-byte; only kernel replaced.')
