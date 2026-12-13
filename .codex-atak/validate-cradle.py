from pathlib import Path
import math
import json
import bpy
from mathutils import Vector
from mathutils.bvhtree import BVHTree

work=Path(__file__).resolve().parent
art=work/"art"
game=work.parents[1]/"Addon/ATAK_TEST/Assets/ATAK/ChestMount"
backup=work/"riferimenti"

def get_bounds(coords):
    return [tuple(round(fn(v[n] for v in coords),7) for n in range(3)) for fn in (min,max)]

def exported(folder,name):
    bpy.ops.wm.read_factory_settings(use_empty=True)
    bpy.ops.import_scene.fbx(filepath=str(folder/(name+".fbx")))
    obj=next(o for o in bpy.context.scene.objects if o.type=="MESH")
    mesh=obj.data
    mesh.calc_loop_triangles()
    poly=[p for p in mesh.polygons if mesh.materials[p.material_index].name=="Phone_Emission"]
    uv=mesh.uv_layers.active
    sig=sorted(tuple(sorted(tuple(round(val,6) for val in (*mesh.vertices[mesh.loops[j].vertex_index].co,*uv.data[j].uv)) for j in p.loop_indices)) for p in poly)
    return dict(name=obj.name,triangles=len(mesh.loop_triangles),origin=list(obj.matrix_world.translation),glass_faces=len(poly),
                mats=[m.name for m in mesh.materials],bounds=get_bounds([obj.matrix_world@v.co for v in mesh.vertices])),sig

report={}
for name in ("ATK_ChestBase","ATK_ChestPanel"):
    prev,old_sig=exported(backup,name)
    latest,new_sig=exported(game,name)
    report[name]={"old":prev,"new":latest,"display_coordinates_and_uv_equal":old_sig==new_sig}
    assert old_sig==new_sig and prev["origin"]==latest["origin"] and prev["name"]==latest["name"]

bpy.ops.wm.open_mainfile(filepath=str(art/"ATK_ChestHinge.blend"))
hinge=bpy.data.objects["Bottom hinge"]
hinge.rotation_euler.x=0
bpy.context.view_layer.update()
objects=[o for o in bpy.context.scene.objects if o.type=="MESH"]
report["closed_extents_mm"]=[round(1000*(b-a),2) for a,b in zip(*get_bounds([ob.matrix_world@v.co for ob in objects for v in ob.data.vertices]))]
phone=bpy.data.objects["Phone body and glass"]
poly=[p for p in phone.data.polygons if phone.data.materials[p.material_index].name=="Phone_Emission"]
center_points=[p.center.copy() for p in poly]
report["glass_normal_clearance"]={}
for angle in range(65,106,5):
    hinge.rotation_euler.x=-math.radians(angle)
    bpy.context.view_layer.update()
    obstacles={}
    for ob in objects:
        if ob==phone: continue
        coords=[ob.matrix_world@v.co for v in ob.data.vertices]
        obstacles[ob.name]=BVHTree.FromPolygons(coords,[tuple(p.vertices) for p in ob.data.polygons])
    direction=(phone.matrix_world.to_3x3()@Vector((0,-1,0))).normalized()
    blocked={}
    for p in center_points:
        world=phone.matrix_world@p
        for name,tree in obstacles.items():
            pos,normal,idx,distance=tree.ray_cast(world+direction*.00002,direction,.03)
            if pos is not None:
                blocked[name]=blocked.get(name,0)+1
                break
    report["glass_normal_clearance"][angle]=dict(faces=len(poly),hits=blocked)
print(json.dumps(report,indent=2))
(art/"ATAK_Cradle_Validation.json").write_text(json.dumps(report,indent=2),encoding="utf-8")


