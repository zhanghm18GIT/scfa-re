"""Generate a boundary test on a local installation of Forged Alliance.
Use the unit's own bind pose and bones. All vertices and faces are synthetic.
"""
import struct
import sys
import zipfile
from pathlib import Path

import numpy as np

src, root = map(Path, sys.argv[1:])
out = root / 'units' / 'meshcheck'
out.mkdir(parents=True, exist_ok=True)
with zipfile.ZipFile(src / 'gamedata/units.scd') as stock:
    name = next(n for n in stock.namelist() if n.lower() == 'units/uel0101/uel0101_lod0.scm')
    original = stock.read(name)
h = struct.unpack_from('<12I', original)
assert h[1] == 5

def solid(name, argb):
    header = [124, 0x100f, 16, 16, 64, 0, 0] + [0]*11
    header += [32, 0x41, 0, 32, 0xff0000, 0xff00, 0xff, 0xff000000, 0x1000, 0, 0, 0, 0]
    (out / (name+'.dds')).write_bytes(b'DDS ' + struct.pack('<31I', *header) + struct.pack('<I',argb)*256)

solid('albedo', 0xff43c9fd)
solid('normal', 0x808080ff)
solid('specular', 0x00180000)
for count in (65536, 65537, 76800, 131072):
    m = 256 if count == 131072 else (150 if count == 76800 else 128)
    i, k = np.indices((256, m))
    a = i.ravel()*np.pi/128
    t = k.ravel()*2*np.pi/m
    r = 8+2.7*np.cos(t)
    p = np.stack((r*np.cos(a), 4+2.7*np.sin(t), r*np.sin(a)),axis=1)/0.08
    n = np.stack((np.cos(t)*np.cos(a),np.sin(t),np.cos(t)*np.sin(a)),axis=1)
    tan = np.stack((-np.sin(a),a*0,np.cos(a)),axis=1)
    uv = np.stack((i.ravel()/256,k.ravel()/m),axis=1)
    v = np.zeros((len(a),17),dtype='<f4')
    v[:,:16] = np.column_stack((p,n,tan,np.cross(n,tan),uv,uv))
    q = i*m+k
    x, y = np.roll(q,-1,axis=0), np.roll(q,-1,axis=1)
    xy = np.roll(x,-1,axis=1)
    f = np.stack((q,y,x,x,y,xy),axis=-1).reshape(-1,3).astype('<u2')
    assert len(np.unique(p,axis=0)) == len(v) == int(f.max())+1
    assert len(np.unique(np.sort(f,axis=1),axis=0)) == len(f)
    if count == 65537:
        f = np.concatenate((f, f[:1]))
    assert len(f) == count
    data = bytearray(original[:h[4]])+v.tobytes()
    data += b'X'*((-len(data))%16+4)+b'TRIS'
    struct.pack_into('<III',data,24,len(v),len(data),f.size)
    data += f.tobytes()
    data += b'X'*((-len(data))%16+4)+b'INFO'
    struct.pack_into('<I',data,36,len(data))
    data += original[h[9]:]
    (out/f'ring{count}.scm').write_bytes(data)
    (out/f'ring{count}_mesh.bp').write_text("""MeshBlueprint {
    LODs = {
        {
            MeshName = "/units/meshcheck/ring%d.scm",
            AlbedoName = "/units/meshcheck/albedo.dds",
            NormalsName = "/units/meshcheck/normal.dds",
            SpecularName = "/units/meshcheck/specular.dds",
            ShaderName = "Unit",
            LODCutoff = 1100,
        },
    },
}
""" % count)
    print(len(v), len(f), f.max())
