from pathlib import Path
import math
import sys
import bpy
from mathutils import Vector

work=Path(__file__).resolve().parent
art=work/"art"
assets=work.parents[1]/"Addon/ATAK_TEST/Assets/ATAK"
bpy.ops.wm.open_mainfile(filepath=str(art/"ATK_ChestHinge.blend"))
scene=bpy.context.scene
def use_surface(name,folder,stem):
    material=bpy.data.materials[name]
    material.use_nodes=True
    nodes=material.node_tree.nodes
    link=material.node_tree.links.new
    nodes.clear()
    output=nodes.new("ShaderNodeOutputMaterial")
    shader=nodes.new("ShaderNodeBsdfPrincipled")
    link(shader.outputs["BSDF"],output.inputs["Surface"])
    def texture(path,linear=False):
        img=bpy.data.images.load(str(path),check_existing=True)
        img.alpha_mode="CHANNEL_PACKED"
        if linear: img.colorspace_settings.name="Non-Color"
        node=nodes.new("ShaderNodeTexImage")
        node.image=img
        return node
    color=texture(folder/(stem+"_BCR.png"))
    link(color.outputs["Color"],shader.inputs["Base Color"])
    link(color.outputs["Alpha"],shader.inputs["Roughness"])
    packed=texture(folder/(stem+"_NMO.png"),True)
    channels=nodes.new("ShaderNodeSeparateColor")
    link(packed.outputs["Color"],channels.inputs["Color"])
    link(channels.outputs["Blue"],shader.inputs["Metallic"])
    # Decode the packed XY tangent normal, rebuild Z and flip the green axis.
    # Keep the original file linked so edits to the game texture update the source.
    def op(operation,*values):
        node=nodes.new("ShaderNodeMath");node.operation=operation
        for i,value in enumerate(values):
            if isinstance(value,(int,float)):node.inputs[i].default_value=value
            else:link(value,node.inputs[i])
        return node.outputs[0]
    r,g=channels.outputs["Red"],channels.outputs["Green"]
    x=op("MULTIPLY_ADD",r,2,-1);y=op("MULTIPLY_ADD",g,-2,1)
    sum_squares=op("MULTIPLY_ADD",x,x,op("MULTIPLY",y,y))
    z=op("SQRT",op("MAXIMUM",0,op("SUBTRACT",1,sum_squares)))
    normal=nodes.new("ShaderNodeCombineColor")
    link(r,normal.inputs["Red"])
    link(op("SUBTRACT",1,g),normal.inputs["Green"])
    link(op("MULTIPLY_ADD",z,.5,.5),normal.inputs["Blue"])
    nm=nodes.new("ShaderNodeNormalMap")
    link(normal.outputs["Color"],nm.inputs["Color"])
    link(nm.outputs["Normal"],shader.inputs["Normal"])
    if stem=="Phone_Alpha":
        a=texture(folder/"Phone_Alpha_Opacity.png",True)
        link(a.outputs["Color"],shader.inputs["Alpha"])

for mat,stem in (("ATK_Holder","ATK_Black"),("ATK_Hardware","ATK_Metal"),("ATK_Rubber","ATK_Rubber")):
    use_surface(mat,assets/"ChestMount",stem)
for mat in ("Phone_Main","Phone_Alpha"):
    use_surface(mat,assets/"Phone/Textures",mat)
glass=bpy.data.materials["Phone_Emission"]
glass.use_nodes=True
shader=glass.node_tree.nodes.get("Principled BSDF")
shader.inputs["Base Color"].default_value=(.0028,.0068,.0095,1)
shader.inputs["Roughness"].default_value=.125
shader.inputs["Metallic"].default_value=.24
shader.inputs["Coat Weight"].default_value=.7
shader.inputs["Coat Roughness"].default_value=.11
shader.inputs["Emission Strength"].default_value=0

if "--save-source" in sys.argv:
    bpy.context.preferences.filepaths.save_version=0
    bpy.ops.wm.save_as_mainfile(filepath=str(art/"ATK_ChestHinge.blend"))

scene.render.engine="CYCLES"
scene.cycles.samples=48
scene.cycles.use_denoising=True
scene.cycles.device="CPU"
try:
    prefs=bpy.context.preferences.addons["cycles"].preferences
    prefs.compute_device_type="OPTIX"
    prefs.refresh_devices()
    for dev in prefs.devices: dev.use=dev.type=="OPTIX"
    if any(d.use for d in prefs.devices): scene.cycles.device="GPU"
except Exception:
    pass
world=bpy.data.worlds.new("Soft studio")
scene.world=world
world.use_nodes=True
bg=world.node_tree.nodes.get("Background")
bg.inputs["Color"].default_value=(.60,.65,.71,1)
bg.inputs["Strength"].default_value=.36
def aim(obj,target):
    obj.rotation_euler=(Vector(target)-obj.location).to_track_quat("-Z","Y").to_euler()
def softbox(name,loc,dimensions,power,color,at):
    bpy.ops.object.light_add(type="AREA",location=loc)
    ob=bpy.context.object;ob.name=name
    ob.data.shape="RECTANGLE";ob.data.size,ob.data.size_y=dimensions
    ob.data.energy=power; ob.data.color=color
    aim(ob,at)
softbox("Large overhead",(-.20,.04,.32),(.19,.27),3.7,(1,.94,.87),(0,.035,.01))
softbox("Right strip",(.19,-.06,.14),(.038,.24),1.75,(.86,.94,1),(0,.032,0))
softbox("Frontal silk",(.055,.20,.21),(.13,.21),1.25,(1,1,1),(0,.035,0))
softbox("Back edge",(-.13,-.17,.08),(.045,.15),1.4,(.81,.88,1),(0,0,0))
bpy.ops.mesh.primitive_plane_add(size=200,location=(0,0,-.0463))
floor=bpy.context.object
mat=bpy.data.materials.new("Studio neutral");mat.use_nodes=True
sh=mat.node_tree.nodes.get("Principled BSDF")
sh.inputs["Base Color"].default_value=(.103,.118,.123,1)
sh.inputs["Roughness"].default_value=.86
floor.data.materials.append(mat)
bpy.ops.object.camera_add()
cam=bpy.context.object
cam.data.type="ORTHO";cam.data.clip_start=.001;cam.data.clip_end=20
scene.camera=cam
scene.render.resolution_x=1400;scene.render.resolution_y=1000
scene.render.resolution_percentage=100
scene.render.image_settings.file_format="PNG"
scene.view_settings.view_transform="AgX"
scene.view_settings.exposure=-.6
hinge=bpy.data.objects["Bottom hinge"]
for tag,angle,location,target,scale in (
    ("aperto",81,(.085,.170,.280),(0,.039,-.005),.248),
    ("chiuso",0,(.158,.288,.169),(0,.008,-.001),.190)):
    hinge.rotation_euler.x=-math.radians(angle)
    cam.location=location;aim(cam,target);cam.data.ortho_scale=scale
    scene.render.filepath=str(work.parent/"Pubblicazione"/"Workshop"/("ATAK_Portatelefono_"+tag+".png"))
    bpy.ops.render.render(write_still=True)


