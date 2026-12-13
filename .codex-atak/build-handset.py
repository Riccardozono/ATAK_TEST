"""Build the handheld phone shell around the original display and grip origin."""
from pathlib import Path
import math
import bpy
import bmesh
from mathutils import Matrix

work = Path(__file__).resolve().parent
art = work / "art"
original = work / "riferimenti" / "MobilePhone_01.fbx"
if not original.exists():
    raise FileNotFoundError(original)
bpy.ops.wm.read_factory_settings(use_empty=True)
bpy.ops.import_scene.fbx(filepath=str(original))
base = bpy.data.objects["MobilePhone"]
collider = bpy.data.objects["UCX_MobilePhone"]
mat = base.data.materials["Phone_Main"]
details = []
# Coordinates are millimetres in the original handheld asset's rest pose.
# Each part takes a sample from the existing PBR atlas. The original UVs are untouched.
swatches = {"shell": (.625, .34, .018), "pad": (.29, .815, .013),
            "black": (.26, .976, .007), "steel": (.081, .487, .008),
            "optic": (.784, .911, .051), "darkoptic": (.783, .645, .036),
            "flash": (.07, .69, .009)}
def select(objects):
    bpy.ops.object.select_all(action="DESELECT")
    for item in objects:
        item.select_set(True)
    bpy.context.view_layer.objects.active = objects[0]

def newmesh(name, verts, faces):
    mesh = bpy.data.meshes.new(name)
    mesh.from_pydata(verts, [], faces)
    mesh.update()
    bm = bmesh.new()
    bm.from_mesh(mesh)
    bmesh.ops.recalc_face_normals(bm, faces=bm.faces[:])
    bm.to_mesh(mesh)
    bm.free()
    obj = bpy.data.objects.new(name, mesh)
    bpy.context.collection.objects.link(obj)
    return obj

def surface(obj, key, bevel=0, smooth=False):
    if bevel:
        select([obj])
        mod = obj.modifiers.new("Mould radius", "BEVEL")
        mod.width = bevel
        mod.segments = 1 if bevel < .23 else 2
        bpy.ops.object.modifier_apply(modifier=mod.name)
    obj.data.materials.clear()
    obj.data.materials.append(mat)
    for face in obj.data.polygons:
        face.material_index = 0
    layer = obj.data.uv_layers.new(name="UVMap")
    uvx, uvy, extent = swatches[key]
    xyz = [v.co for v in obj.data.vertices]
    lo = [min(v[i] for v in xyz) for i in range(3)]
    hi = [max(v[i] for v in xyz) for i in range(3)]
    for face in obj.data.polygons:
        face.use_smooth = smooth and abs(face.normal.z)<.998
        a, b = [0,1] if key in ("optic","darkoptic") else sorted((0,1,2), key=lambda k: abs(face.normal[k]))[:2]
        for lid in face.loop_indices:
            pt = xyz[obj.data.loops[lid].vertex_index]
            u = (pt[a]-lo[a]) / max(.0001, hi[a]-lo[a])
            v = (pt[b]-lo[b]) / max(.0001, hi[b]-lo[b])
            layer.data[lid].uv = (uvx + (2*u-1)*extent, uvy + (2*v-1)*extent)
    obj.data.transform(Matrix.Scale(.001,4))
    details.append(obj)
    return obj

def rounded(cx,cy,w,h,r,segments=7):
    points=[]
    for sx,sy,start in [(1,1,0),(-1,1,90),(-1,-1,180),(1,-1,270)]:
        for i in range(segments+1):
            t=math.radians(start+90*i/segments)
            points.append((cx+sx*(w/2-r)+r*math.cos(t),cy+sy*(h/2-r)+r*math.sin(t)))
    return points

def circle(cx,cy,r,n=32):
    return [(cx+r*math.cos(2*math.pi*i/n), cy+r*math.sin(2*math.pi*i/n)) for i in range(n)]

def loft(name,rings,closed=False):
    n=len(rings[0][0]); faces=[]; vertices=[]
    for row,(loop,z) in enumerate(rings):
        vertices.extend((x,y,z) for x,y in loop)
        if row:
            for i in range(n):
                j=(i+1)%n; a=row*n
                faces.append((a-n+i,a-n+j,a+j,a+i))
    if closed:
        a=(len(rings)-1)*n
        faces.extend((a+i,a+(i+1)%n,(i+1)%n,i) for i in range(n))
    else:
        faces.append(tuple(reversed(range(n))))
        faces.append(tuple((len(rings)-1)*n+i for i in range(n)))
    return newmesh(name,vertices,faces)

def slab(name,loop,z0,z1,key,edge=.13):
    return surface(loft(name,[(loop,z0),(loop,z1)]),key,edge)
def capsule(name,cx,cy,w,h,z0,z1,key,r=None):
    return slab(name,rounded(cx,cy,w,h,min(w,h)*.47 if r is None else r,5),z0,z1,key)
def cut(obj,tool):
    select([obj])
    mod=obj.modifiers.new("Machined opening","BOOLEAN")
    mod.operation="DIFFERENCE"
    mod.solver="EXACT"
    mod.object=tool
    bpy.ops.object.modifier_apply(modifier=mod.name)
    bpy.data.objects.remove(tool,do_unlink=True)

cx,cy=-4.5,24.5
def outline(w,h,r):return rounded(cx,cy,w,h,r)
# Around the sidewall the mould rolls back inward twice, defining a visible mid-frame seam.
wall=loft("Impact band and raised glass lip",[
    (outline(74.8,148.8,11.3),9.2),(outline(76.5,150.5,12),10.05),
    (outline(76.9,150.9,12.2),11.1),(outline(76.9,150.9,12.2),15.85),
    (outline(76.6,150.6,12.1),16.08),(outline(76.95,150.95,12.2),16.37),
    (outline(76.85,150.85,12.15),17.55),(outline(75.75,149.75,11.7),18.33),
    (outline(71.55,145.55,10.05),18.33),(outline(70.95,144.95,9.75),17.95),
    (outline(71.05,145.05,9.8),10.25),(outline(72.0,146.0,10.2),9.2)],True)
# Actual opening in the short side for USB-C.
def rounded_xz(name,x,y,z,w,h,depth,r):
    loop=rounded(x,z,w,h,r,8); n=len(loop)
    verts=[(px,dy,pz) for dy in (y-depth/2,y+depth/2) for px,pz in loop]
    faces=[tuple(range(n)),tuple(reversed(range(n,n*2)))]
    faces.extend((i,(i+1)%n,n+(i+1)%n,n+i) for i in range(n))
    return newmesh(name,verts,faces)
cut(wall,rounded_xz("Port clearance",cx,-50.5,14.4,11.9,4.4,7,1.8))
# Speaker openings and cable shield are separate from the screen.
for x in [-26.6,-24.4,-22.2,-20.0,11.0,13.2,15.4,17.6]:
    cut(wall,rounded_xz("Acoustic perforation",x,-50.5,14.4,1.05,2.1,7,.50))
surface(wall,"shell",.08,True)
surface(rounded_xz("USB-C recessed receptacle",cx,-49.16,14.4,10.9,3.8,.29,1.65),"black",.09)
surface(rounded_xz("USB-C central tongue",cx,-49.46,14.4,7.6,.64,.53,.27),"steel",.06)

# Rear shell has genuine through-apertures, fitted concentrically to the original optics.
lenses=[(18.66,84.81),(4.77,76.92),(18.66,68.91)]
flashpt=(14.03,76.92)
rear=loft("Replaceable rear shell",[(outline(74.6,148.65,11.15),9.3),
                                     (outline(74.6,148.65,11.15),10.75)])
for x,y in lenses:cut(rear,loft("Optics aperture",[(circle(x,y,5.55),6),(circle(x,y,5.55),13)]))
cut(rear,loft("Flash aperture",[(circle(*flashpt,2.45),6),(circle(*flashpt,2.45),13)]))
surface(rear,"shell",.22)
# Each optical window uses a beveled metal rim, light trap and convex glass.
for i,(x,y) in enumerate(lenses):
    def opticring(name,profile,key):
        return surface(loft(name,[(circle(x,y,r),z) for r,z in profile],True),key,0,True)
    opticring(f"Lens {i+1} rubber seal",[(6.85,9.48),(6.65,8.85),(6.12,8.64),(5.63,9.4)],"black")
    opticring(f"Lens {i+1} machined seat",[(6.13,9.1),(6.16,8.44),(5.93,8.24),
                                        (5.66,8.24),(5.46,8.49),(5.5,9.3)],"steel")
    opticring(f"Lens {i+1} internal baffle",[(5.68,8.57),(5.4,8.38),(4.93,8.44),(4.74,8.74)],"pad")
    surface(loft(f"Lens {i+1} coated optics",[(circle(x,y,4.99),8.92),(circle(x,y,4.96),8.7),
         (circle(x,y,3.62),8.49),(circle(x,y,1.6),8.41)]),"optic",0,True)
x,y=flashpt
surface(loft("Flash sealing ring",[(circle(x,y,2.75,24),9.55),(circle(x,y,2.64,24),8.91),
                                (circle(x,y,2.08,24),8.91),(circle(x,y,2.06,24),9.55)],True),"black",0,True)
surface(loft("Flash diffuser",[(circle(x,y,2.06,24),9.28),(circle(x,y,2.04,24),8.98)]),"flash",.04)

# The rear grip pad is inset with a small relief border. Narrow ribs fade at both ends.
capsule("Rear grip insert seal",cx,6.6,61,83,9.04,9.53,"black",6.6)
capsule("Textured grip insert",cx,6.6,59.7,81.7,8.91,9.36,"pad",6.2)
for i in range(13):
    y=-26.0+i*5.45
    for s in (-1,1):
        a,b=cx+s*3.3,cx+s*24.4
        poly=[(a,y-.31),(b,y+3.86),(b,y+4.1),(a,y+.58)]
        slab("Shallow diagonal moulding",poly,8.64,9.01,"pad",.095)

# Individual key caps, shoulder texture and lanyard eyelet relief.
for side in (-1,1):
    x=cx+side*38.35
    for iy in [-30,-24,-18,-12,28,34,40,46]:
        basey=cy+iy
        poly=[(x-side*.43,basey-1.6),(x+side*.78,basey-.88),
              (x+side*.78,basey+.95),(x-side*.43,basey+1.6)]
        slab("Overmoulded side grip",poly,11.22,16.05,"pad",.2)
for s,y,h in [(1,60.9,13),(1,42.5,10),(-1,52.2,12.3)]:
    x=cx+s*38.3
    capsule("Sealed key surround",x,y,1.9,h+1.25,12.02,16.25,"black",.86)
    capsule("Volume and side key",x+s*.78,y,1.23,h,12.47,15.8,"pad",.57)
    for off in (-1.6,0,1.6):
        capsule("Key tactile rib",x+s*1.35,y+off,.34,.45,12.93,15.31,"shell",.12)
# Guard shoulders terminate above the sidewalls, with sloped transition faces.
for sy in (-1,1):
    for sx in (-1,1):
        x=cx+sx*29.65; y=cy+sy*70.5
        a=[(x+sx*6.6,y-sy*5.3),(x+sx*6.3,y-sy*7.7),
           (x+sx*3.4,y-sy*7.5),(x-sx*4.25,y+sy*.2),
           (x-sx*5.9,y+sy*2.7),(x-sx*3.5,y+sy*3.62),
           (x+sx*1.4,y+sy*2.88),(x+sx*4.8,y+sy*.8)]
        slab("Corner impact shield",a,8.69,9.73,"pad",.28)

# Save a reusable, geometry-only world-space FBX for the hinged version.
def export(path, objects):
    select(objects)
    bpy.ops.export_scene.fbx(filepath=str(path),use_selection=True,object_types={"MESH"},
        axis_forward="-Z",axis_up="Y",apply_scale_options="FBX_SCALE_UNITS",bake_anim=False,add_leaf_bones=False,
        use_custom_props=True,path_mode="STRIP")
select(details); bpy.ops.object.join()
shell=bpy.context.object
shell.name="Handset shell and optics"
export(art/"ATK_Handset_Details.fbx",[shell])
bpy.context.preferences.filepaths.save_version=0
bpy.ops.wm.save_as_mainfile(filepath=str(art/"ATK_Handset.blend"))
select([base,shell]); bpy.ops.object.join()
base.name="MobilePhone"
export(art/"MobilePhone_01.candidate.fbx",[base,collider])
print("HANDSET_READY",len(base.data.polygons))

