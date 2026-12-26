"""Build a synthetic high-count triangle LIST for a last-slice test.
The middle 16,744,448 triangles deliberately repeat one face, not unique geometry.
"""
import struct
import sys
from pathlib import Path
root = Path(sys.argv[1]) / 'units' / 'meshcheck'
source = (root / 'ring65536.scm').read_bytes()
h = struct.unpack_from('<12I',source)
assert h[8] == 3*65536
front = source[h[7]:h[7]+32768*6]
tail = source[h[7]+32768*6:h[7]+65536*6]
pad = 256*65536 - 32768
data = bytearray(source[:h[7]])
data += front
data += front[384:390]*pad
data += tail
data += b'X'*((-len(data))%16+4)+b'INFO'
count = 65536 + pad
assert count == 16809984
struct.pack_into('<II',data,32,count*3,len(data))
data += source[h[9]:]
(root / 'ring16809984.scm').write_bytes(data)
(root / 'ring16809984_mesh.bp').write_text((root / 'ring65536_mesh.bp').read_text().replace('ring65536.scm','ring16809984.scm'))
print(count, len(data))
