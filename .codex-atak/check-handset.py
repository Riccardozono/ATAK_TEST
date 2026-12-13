from pathlib import Path
import bpy, hashlib, struct, json
import numpy as np
from io_scene_fbx import parse_fbx
work=Path(__file__).resolve().parent
art=work/"art"
original=work/"riferimenti/MobilePhone_01.fbx"
candidate=art/"MobilePhone_01.candidate.fbx"
live=work.parents[1]/"Addon/ATAK_TEST/Assets/ATAK/Phone/MobilePhone_01.fbx"
def sig(path):
    bpy.ops.wm.read_factory_settings(use_empty=True)
    bpy.ops.import_scene.fbx(filepath=str(path))
    o=bpy.data.objects['MobilePhone']; c=bpy.data.objects['UCX_MobilePhone']
    result={}
    result['objects']=sorted(ob.name for ob in bpy.context.scene.objects)
    result['materials']=[m.name for m in o.data.materials]
    result['properties']={k:str(v) for k,v in c.items()}
    for ob,key in [(c,'collider'),(o,'Phone_Emission'),(o,'Phone_Alpha')]:
        uv=ob.data.uv_layers.active
        faces=[]
        count=0
        for p in ob.data.polygons:
            if key!='collider' and ob.data.materials[p.material_index].name!=key: continue
            corners=[]
            for li in p.loop_indices:
                idx=ob.data.loops[li].vertex_index
                point=ob.matrix_world @ ob.data.vertices[idx].co
                vals = tuple(point)+(tuple(uv.data[li].uv) if uv else ())
                corners.append(tuple(round(v,6)+0. for v in vals))
            faces.append(sorted(corners));count+=1
        result[key]=[count,hashlib.sha256(repr(sorted(faces)).encode()).hexdigest()]
    result['pivot']=np.array(o.matrix_world).round(5).tolist()
    result['tris']=sum(len(p.vertices)-2 for p in o.data.polygons)
    a=np.array([o.matrix_world@v.co for v in o.data.vertices])
    result['dimensions_mm']=np.round((a.max(axis=0)-a.min(axis=0))*1000,3).tolist()
    top,_=parse_fbx.parse(str(path))
    s=next(e for e in top.elems if e.id==b'GlobalSettings')
    props=next(e for e in s.elems if e.id==b'Properties70')
    result['fbx_axes_units']={p.props[0].decode():p.props[-1] for p in props.elems if p.props[0].decode() in ('UpAxis','UpAxisSign','FrontAxis','FrontAxisSign','CoordAxis','CoordAxisSign','UnitScaleFactor')}
    return result
a=sig(original);b=sig(candidate)
print('OLD',json.dumps(a));print('NEW',json.dumps(b))
for k in ('objects','materials','properties','collider','Phone_Emission','Phone_Alpha','pivot','fbx_axes_units'):
    assert a[k]==b[k],k
assert b['tris']>a['tris']
assert live.read_bytes()==candidate.read_bytes()
print('HANDSET_ASSET_MATCH',hashlib.sha256(live.read_bytes()).hexdigest())

