from pathlib import Path
import math
import sys

import bmesh
import bpy
from mathutils import Matrix


def select(objects):
    bpy.ops.object.select_all(action="DESELECT")
    for obj in objects:
        obj.select_set(True)
    bpy.context.view_layer.objects.active = objects[0]


def point(x, y, z):
    # Dimensions are specified as Enfusion X, Y (up), Z (forward).
    return x, z, y


def finish_part(obj, material, radius, segments=3):
    obj.data.materials.append(material)
    if radius <= 0:
        return obj
    bevel = obj.modifiers.new("Molded edge", "BEVEL")
    bevel.width = radius
    bevel.segments = segments
    bpy.ops.object.modifier_apply(modifier=bevel.name)
    return obj


def box(name, center, size, material, radius=0.002, segments=3):
    bpy.ops.mesh.primitive_cube_add(size=1, location=point(*center))
    obj = bpy.context.object
    obj.name = name
    obj.dimensions = point(*size)
    bpy.ops.object.transform_apply(location=False, rotation=False, scale=True)
    return finish_part(obj, material, radius, segments)


def plate(name, outline, depth, material, radius=0.001):
    mesh = bpy.data.meshes.new(name)
    n = len(outline)
    vertices = [point(x, y, z) for z in depth for x, y in outline]
    faces = [tuple(reversed(range(n))), tuple(range(n, 2 * n))]
    faces += [(i, (i + 1) % n, (i + 1) % n + n, i + n) for i in range(n)]
    mesh.from_pydata(vertices, [], faces)
    mesh.update()
    edit = bmesh.new()
    edit.from_mesh(mesh)
    bmesh.ops.recalc_face_normals(edit, faces=list(edit.faces))
    edit.to_mesh(mesh)
    edit.free()
    obj = bpy.data.objects.new(name, mesh)
    bpy.context.scene.collection.objects.link(obj)
    select([obj])
    return finish_part(obj, material, radius)


def cylinder(name, center, axis, length, radius, material, bevel=0.00035, vertices=20):
    rotation = {"X": (0, math.pi / 2, 0), "Z": (math.pi / 2, 0, 0)}[axis]
    bpy.ops.mesh.primitive_cylinder_add(
        vertices=vertices, radius=radius, depth=length, location=point(*center),
        rotation=rotation,
    )
    obj = bpy.context.object
    obj.name = name
    return finish_part(obj, material, bevel, segments=2)


def clipped_outline(half_width, bottom, top, corner):
    x = half_width
    return [(-x + corner, bottom), (x - corner, bottom), (x, bottom + corner),
            (x, top - corner), (x - corner, top), (-x + corner, top),
            (-x, top - corner), (-x, bottom + corner)]


def join_at_origin(name, objects):
    select(objects)
    bpy.ops.object.join()
    obj = bpy.context.object
    obj.name = name
    bpy.ops.object.transform_apply(location=True, rotation=True, scale=True)
    obj["usage"] = "render"
    return obj


def export(name, parts, root):
    copies = []
    for part in parts:
        copy = part.copy()
        copy.data = part.data.copy()
        bpy.context.scene.collection.objects.link(copy)
        copies.append(copy)
    obj = join_at_origin(name, copies)
    bpy.ops.export_scene.fbx(
        filepath=str(root / f"{name}.fbx"), use_selection=True,
        object_types={"MESH"}, axis_forward="Y", axis_up="Z", bake_anim=False,
        add_leaf_bones=False, use_custom_props=True, path_mode="STRIP",
    )
    bpy.data.objects.remove(obj, do_unlink=True)


def artwork_collection(name, parts):
    collection = bpy.data.collections.new(name)
    bpy.context.scene.collection.children.link(collection)
    for part in parts:
        for source in tuple(part.users_collection):
            source.objects.unlink(part)
        collection.objects.link(part)
    return collection


art = Path(__file__).resolve().parent / "art"
project = art.parents[1] / "Addon" / "ATAK_TEST"
root = project / "Assets" / "ATAK" / "ChestMount"
bpy.ops.wm.open_mainfile(filepath=str(art / "ATK_ChestMount.blend"))
bpy.context.preferences.filepaths.save_version = 0
phone = bpy.data.objects["ATK_ChestMount"]
for obj in list(bpy.context.scene.objects):
    if obj != phone:
        bpy.data.objects.remove(obj, do_unlink=True)
phone.name = "Phone body and glass"

holder = bpy.data.materials["ATK_Holder"]
hardware = bpy.data.materials["ATK_Hardware"]
phone_materials = {"Phone_Main", "Phone_Emission", "Phone_Alpha"}
mesh = bmesh.new()
mesh.from_mesh(phone.data)
old_holder_faces = [face for face in mesh.faces if phone.data.materials[face.material_index].name not in phone_materials]
bmesh.ops.delete(mesh, geom=old_holder_faces, context="FACES_ONLY")
bmesh.ops.delete(mesh, geom=[v for v in mesh.verts if not v.link_faces], context="VERTS")
mesh.to_mesh(phone.data)
mesh.free()
select([phone])
bpy.ops.object.material_slot_remove_unused()

hinge_y = -0.041
hinge_z = 0.012
phone.data.transform(
    Matrix.Translation(point(0, 0.039, 0.0135))
    @ Matrix.Rotation(math.pi, 4, "Z")
    @ Matrix.Diagonal((0.94, 1.0, 0.92, 1.0))
)

# The closed phone faces the body. Once unfolded, +X is the viewer's right
# and +Y (the top of the phone) extends away from the player.
screen_id = next(i for i, material in enumerate(phone.data.materials) if material.name == "Phone_Emission")
screen_faces = [face for face in phone.data.polygons if face.material_index == screen_id]
screen_coords = [phone.data.vertices[index].co for face in screen_faces for index in face.vertices]
x_min, x_max = min(v.x for v in screen_coords), max(v.x for v in screen_coords)
y_min, y_max = min(v.z for v in screen_coords), max(v.z for v in screen_coords)
uv = phone.data.uv_layers.active.data
for face in screen_faces:
    for loop_id in face.loop_indices:
        v = phone.data.vertices[phone.data.loops[loop_id].vertex_index].co
        uv[loop_id].uv = ((v.x - x_min) / (x_max - x_min), (v.z - y_min) / (y_max - y_min))

def round_outline(outline, radius, segments=4):
    """Fillet the vertices of a convex or concave stamped profile in its plane."""
    import mathutils
    pts = [mathutils.Vector(p) for p in outline]
    result = []
    for i, p in enumerate(pts):
        last = pts[(i-1) % len(pts)]
        following = pts[(i+1) % len(pts)]
        a, b = (last-p).normalized(), (following-p).normalized()
        angle = a.angle(b)
        if abs(angle-math.pi) < 0.0001:
            result.append(tuple(p))
            continue
        tangent = min(radius/math.tan(angle/2), (last-p).length*.42, (following-p).length*.42)
        r = tangent*math.tan(angle/2)
        center = p+(a+b).normalized()*r/math.sin(angle/2)
        start = p+a*tangent-center
        end = p+b*tangent-center
        sweep = math.atan2(start.x*end.y-start.y*end.x, start.dot(end))
        for j in range(segments+1):
            t = math.atan2(start.y,start.x)+sweep*j/segments
            result.append((center.x+r*math.cos(t),center.y+r*math.sin(t)))
    return result


def rounded_rect(left, bottom, right, top, radius):
    return round_outline([(left,bottom),(right,bottom),(right,top),(left,top)],radius,6)


def through_plate(name, contour, holes, depth, material, edge):
    # Cut the molding in a single piece, including bevelled walls around every opening.
    obj = plate(name, contour, depth, material, 0)
    for hole in holes:
        tool = plate("Cut",hole,(depth[0]-.008,depth[1]+.008),material,0)
        select([obj])
        mod = obj.modifiers.new("Mold opening","BOOLEAN")
        mod.operation = "DIFFERENCE"
        mod.solver = "EXACT"
        mod.object = tool
        bpy.ops.object.modifier_apply(modifier=mod.name)
        bpy.data.objects.remove(tool,do_unlink=True)
    select([obj])
    mod = obj.modifiers.new("Edge fillet","BEVEL")
    mod.width, mod.segments = edge, 3
    bpy.ops.object.modifier_apply(modifier=mod.name)
    return obj


def rib(name, a, b, width, heights, material):
    dx,dy=b[0]-a[0],b[1]-a[1]
    length=math.hypot(dx,dy)
    px,py=-dy*width/length*.5,dx*width/length*.5
    contour=[(a[0]+px,a[1]+py),(b[0]+px,b[1]+py),
             (b[0]-px,b[1]-py),(a[0]-px,a[1]-py)]
    return plate(name,round_outline(contour,width*.45),heights,material,.0004)


def fastener(name, center, axis, radius):
    """Low dome, six-lobe socket and recessed socket floor in one watertight mesh."""
    x,y,z=center
    count=36
    rings=[]
    for r,h,lobe in ((radius*.90,-.00035,0),(radius,0,0),(radius*.94,.00024,0),
                     (radius*.70,.00048,0),(radius*.43,.00051,.15),
                     (radius*.41,-.00010,.15)):
        ring=[]
        for i in range(count):
            angle=2*math.pi*i/count
            rr=r*(1+lobe*math.cos(6*angle))
            u,v=rr*math.cos(angle),rr*math.sin(angle)
            if axis=="Z":
                ring.append(point(x+u,y+v,z+h))
            elif axis=="X":
                ring.append(point(x+h,y+u,z+v))
            else:
                ring.append(point(x-h,y+u,z+v))
        rings.append(ring)
    verts=[p for ring in rings for p in ring]
    faces=[tuple(reversed(range(count)))]
    for i in range(len(rings)-1):
        for j in range(count):
            k=(j+1)%count
            faces.append((i*count+j,i*count+k,(i+1)*count+k,(i+1)*count+j))
    faces.append(tuple(range((len(rings)-1)*count,len(rings)*count)))
    mesh=bpy.data.meshes.new(name)
    mesh.from_pydata(verts,[],faces)
    bm=bmesh.new()
    bm.from_mesh(mesh)
    bmesh.ops.recalc_face_normals(bm,faces=list(bm.faces))
    bm.to_mesh(mesh)
    bm.free()
    obj=bpy.data.objects.new(name,mesh)
    bpy.context.scene.collection.objects.link(obj)
    mesh.materials.append(hardware)
    return obj


def project_uv(part):
    # One 64 mm repeat in each direction; project in object/world space to avoid
    # zero-area or stretched UVs on the broad extrusion faces and bevels.
    bpy.context.view_layer.update()
    uv=part.data.uv_layers.active or part.data.uv_layers.new(name="UVMap")
    rot=part.matrix_world.to_3x3()
    for face in part.data.polygons:
        n=rot@face.normal
        axis=max(range(3),key=lambda j:abs(n[j]))
        tangents=((1,2),(0,2),(0,1))[axis]
        for j in face.loop_indices:
            p=part.matrix_world@part.data.vertices[part.data.loops[j].vertex_index].co
            uv.data[j].uv=(p[tangents[0]]/.064,p[tangents[1]]/.064)
    # Smooth the curved molding sidewalls only; planar faces and chamfer normals
    # remain distinct. Weighted normals keep the broad panels optically flat.
    select([part])
    for face in part.data.polygons:
        face.use_smooth=True
    mod=part.modifiers.new("Mold normals","WEIGHTED_NORMAL")
    mod.keep_sharp=True
    bpy.ops.object.modifier_apply(modifier=mod.name)


rubber=bpy.data.materials.get("ATK_Rubber") or bpy.data.materials.new("ATK_Rubber")
rubber.diffuse_color=(.025,.028,.029,1)
rubber.use_nodes=True
rubber_bsdf=rubber.node_tree.nodes.get("Principled BSDF")
rubber_bsdf.inputs["Base Color"].default_value=(.025,.028,.029,1)
rubber_bsdf.inputs["Roughness"].default_value=.79

# The carrier-facing plate has through apertures for the straps and open windows
# between its reinforcing ribs; the two rear bridges leave a real webbing gap.
base_contour=round_outline([
    (-.059,-.042),(-.052,-.046),(.052,-.046),(.059,-.042),(.061,-.028),
    (.057,-.014),(.057,.007),(.061,.019),(.060,.029),(.052,.036),
    (.019,.036),(.015,.033),(-.015,.033),(-.019,.036),(-.052,.036),
    (-.060,.029),(-.061,.019),(-.057,.007),(-.057,-.014),(-.061,-.028)
],.0025)
windows=[]
for sign in (-1,1):
    aperture=[(.008,-.020),(.032,-.023),(.041,-.015),(.041,-.001),
              (.019,.019),(.008,.015)]
    windows.append(round_outline([(sign*x,y) for x,y in aperture],.0032))
    for y in (-.028,.024):
        x=sign*.037
        windows.append(rounded_rect(x-.011,y-.0019,x+.011,y+.0019,.0016))
base_parts=[through_plate("One-piece slotted backplate",base_contour,windows,
                          (-.0022,.0027),holder,.00065)]
for sign,side in ((-1,"Left"),(1,"Right")):
    # Thread the retaining bands through both slots. The return sits behind
    # the vest surface, while the front is lower than the rubber stops.
    center=sign*.033
    base_parts.append(box(f"{side} retention band",(center,-.002,.00353),
                          (.013,.053,.00142),rubber,.00056))
    for y in (-.028,.024):
        base_parts.append(box(f"{side} strap fold",(center,y,-.0021),
                              (.013,.00285,.0127),rubber,.00065))
    base_parts.append(box(f"{side} rear anchor",(center,-.002,-.008),
                          (.013,.053,.0021),rubber,.00065))
    for dx in (-.0053,.0053):
        base_parts.append(box(f"{side} bound edge",(center+dx,-.002,.00419),
                              (.00065,.049,.00048),holder,.00019,2))
    for y in (.013,.015,.017):
        base_parts.append(box(f"{side} bar tack",(center,y,.00426),
                              (.0098,.00072,.00048),holder,.00019,2))
    x=sign*.046
    base_parts.append(box(f"{side} flexible rear bridge",(x,-.002,-.00485),
                          (.012,.054,.0016),rubber,.00075))
    for y in (-.028,.024):
        base_parts.append(box(f"{side} bridge return",(x,y,-.0026),
                              (.012,.004,.0059),holder,.00065))
    base_parts.append(rib(f"{side} diagonal molded stiffener",(sign*.009,-.026),
                          (sign*.047,-.019),.0025,(.0022,.00415),holder))
    base_parts.append(rib(f"{side} shoulder molded stiffener",(sign*.024,.017),
                          (sign*.048,-.005),.0026,(.0022,.00415),holder))
    base_parts.append(plate(f"{side} support buttress",round_outline([
        (sign*.034,-.043),(sign*.050,-.043),(sign*.050,-.028),
        (sign*.042,-.030),(sign*.035,-.035)],.0015),(.0023,.0114),holder,.0011))
    base_parts.append(cylinder(f"{side} pivot boss",(sign*.043,hinge_y,hinge_z),
                               "X",.0123,.00495,holder,.00045,32))
    base_parts.append(cylinder(f"{side} pin-end washer",(sign*.0495,hinge_y,hinge_z),
                               "X",.00070,.00380,hardware,.00012,32))
    base_parts.append(fastener(f"{side} pivot drive",(sign*.0499,hinge_y,hinge_z),
                               "X" if sign>0 else "-X",.00305))
    base_parts.append(plate(f"{side} rubber closed-stop",rounded_rect(
        sign*.052-.004,.013,sign*.052+.004,.027,.00185),(.0024,.0051),rubber,.00048))
    base_parts.append(fastener(f"{side} retained bridge screw",(sign*.047,-.021,.0029),
                               "Z",.00215))
base_parts.append(cylinder("Axle",(0,hinge_y,hinge_z),"X",.094,.00222,hardware,.00022,28))
base_parts.append(plate("Integral latch socket",rounded_rect(-.013,.028,.013,.036,.0018),
                        (.0023,.0065),holder,.0008))
base_parts.append(box("Latch strike tongue",(0,.0325,.0067),(.017,.0021,.0011),hardware,.00038))
for i in range(-3,4):
    base_parts.append(box("Latch grip flute",(.0029*i,.0297,.00648),
                          (.00125,.003,.00086),holder,.00034,2))

# A depth-relieved open cradle shows the separate phone body, camera island,
# buttons and case line. Its four corner cups capture the phone without
# obstructing the live glass or blocking access to controls and charging port.
frame=round_outline([
    (-.071,.012),(-.065,.003),(-.033,.003),(-.028,.005),(.028,.005),(.033,.003),
    (.065,.003),(.071,.011),(.071,.026),(.068,.030),(.068,.053),
    (.071,.057),(.071,.067),(.065,.075),(.016,.075),(.010,.078),
    (-.010,.078),(-.016,.075),(-.065,.075),(-.071,.067),(-.071,.057),
    (-.068,.053),(-.068,.030),(-.071,.026)],.0026)
window=round_outline([(-.066,.015),(-.060,.009),(.058,.009),(.066,.015),
    (.066,.063),(.060,.070),(.018,.070),(.012,.065),(-.012,.065),
    (-.018,.070),(-.060,.070),(-.066,.063)],.0025)
panel_parts=[through_plate("Open-back capture cradle",frame,[window],(.0046,.0077),holder,.00060)]
for sign,side in ((-1,"Left"),(1,"Right")):
    for y,dy in ((.013,1),(.065,-1)):
        cup=[(.061,y-dy*.008),(.0664,y-dy*.008),(.0714,y-dy*.003),
             (.0720,y+dy*.0075),(.0704,y+dy*.013),(.0688,y+dy*.012),(.0688,y),
             (.064,y-dy*.004),(.060,y-dy*.004)]
        panel_parts.append(plate(f"{side} corner cup",round_outline([(sign*x,h) for x,h in cup],.0009),
                                 (-.0027,.0065),holder,.00065))
        panel_parts.append(plate(f"{side} compliant lip",round_outline([
            (sign*.066,y-dy*.006),(sign*.069,y-dy*.0053),(sign*.0714,y-dy*.0008),
            (sign*.0714,y+dy*.0065),(sign*.0691,y+dy*.007),
            (sign*.0687,y),(sign*.0655,y-dy*.003)],.00085),
            (-.00340,-.0023),rubber,.00032))
    yy=.0027
    knuckle_leaf=[(.0185,yy-.005),(.037,yy-.005),(.038,yy+.005),
                  (.034,yy+.0085),(.0225,yy+.0085),(.0185,yy+.004)]
    panel_parts.append(plate(f"{side} moving hinge gusset",round_outline(
        [(sign*x,h) for x,h in knuckle_leaf],.0013),(.0002,.0061),holder,.0007))
    panel_parts.append(cylinder(f"{side} moving hinge barrel",(sign*.028,0,0),"X",
                                .0162,.00425,holder,.00032,28))
    for x in (.0193,.0367):
        panel_parts.append(cylinder(f"{side} friction bushing",(sign*x,0,0),"X",
                                    .00082,.00385,rubber,.00012,24))
    for x in (.023,.033):
        panel_parts.append(fastener(f"{side} hinge leaf screw",(sign*x,.0068,.0076),
                                   "Z",.00170))
panel_parts.append(plate("Retaining paddle",round_outline([
    (-.011,.066),(.011,.066),(.012,.074),(.0095,.0789),
    (.006,.0808),(-.006,.0808),(-.0095,.0789),(-.012,.074)],.0015),
    (.0055,.0083),holder,.00065))
for y in (.0728,.0748,.0768):
    panel_parts.append(rib("Elastomer latch tread",(-.0065,y),(.0065,y),.00090,
                           (.00814,.00885),rubber))
for part in base_parts+panel_parts:
    project_uv(part)

# Extra details authored for the loose handset come from the identical local
# coordinate system as MobilePhone_01.fbx. Apply the same composed transform
# used to build the original panel from the handset, keeping the live UVs.
details_path=art/"ATK_Handset_Details.fbx"
if details_path.exists():
    before=set(bpy.data.objects)
    bpy.ops.import_scene.fbx(filepath=str(details_path))
    details=[obj for obj in bpy.data.objects if obj not in before and obj.type=="MESH"]
    transform=(Matrix.Translation(point(0,.039,.0135))
               @ Matrix.Rotation(math.pi,4,"Z") @ Matrix.Diagonal((.94,1.,.92,1.))
               @ Matrix.Rotation(math.pi,4,"Z") @ Matrix.Rotation(math.pi/2,4,"X")
               @ Matrix.Rotation(math.pi/2,4,"Z") @ Matrix.Translation((.0045,-.0245,-.0015)))
    for obj in details:
        world=obj.matrix_world.copy()
        obj.parent=None
        obj.matrix_world=Matrix.Identity(4)
        obj.data.transform(transform@world)
        for i,mat in enumerate(obj.data.materials):
            if mat and mat.name.split(".")[0] in phone_materials:
                obj.data.materials[i]=bpy.data.materials[mat.name.split(".")[0]]
        panel_parts.append(obj)
panel_parts.insert(0,phone)

if "--panel-only" not in sys.argv:
    export("ATK_ChestBase",base_parts,root)
if "--base-only" not in sys.argv:
    export("ATK_ChestPanel",panel_parts,root)
artwork_collection("Fixed mount",base_parts)
phone_collection=artwork_collection("Hinged phone",panel_parts)
hinge=bpy.data.objects.new("Bottom hinge",None)
phone_collection.objects.link(hinge)
hinge.location=point(0,hinge_y,hinge_z)
hinge.rotation_euler.x=-math.radians(75)
hinge.empty_display_size=.012
for part in panel_parts:
    part.parent=hinge
select([hinge])
bpy.ops.wm.save_as_mainfile(filepath=str(art/"ATK_ChestHinge.blend"))
print("ATAK_HINGE",len(base_parts),len(panel_parts),len(screen_faces),details_path.exists())

