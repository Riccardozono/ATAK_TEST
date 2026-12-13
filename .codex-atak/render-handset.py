from pathlib import Path
import math,bpy
from mathutils import Vector,Matrix
root=Path(__file__).resolve().parent
art=root/"art"
tex=root.parents[0]/"Addon/ATAK_TEST/Assets/ATAK/Phone/Textures"
bpy.ops.wm.open_mainfile(filepath=str(art/"ATK_Handset.blend"))
bpy.context.preferences.filepaths.save_version=0
def shader(matname):
    m=bpy.data.materials[matname];m.use_nodes=True;m.node_tree.nodes.clear()
    nt=m.node_tree; out=nt.nodes.new("ShaderNodeOutputMaterial");bs=nt.nodes.new("ShaderNodeBsdfPrincipled")
    nt.links.new(bs.outputs[0],out.inputs[0]);return nt,bs
def bitmap(nt,name,space):
    folder = root/"riferimenti" if name == 'Phone_Emission_BCR.png' else tex
    im=bpy.data.images.load(str(folder/name),check_existing=True);im.colorspace_settings.name=space;im.alpha_mode='CHANNEL_PACKED'
    t=nt.nodes.new("ShaderNodeTexImage");t.image=im
    return t
nt,bs=shader('Phone_Main')
bcr=bitmap(nt,'Phone_Main_BCR.png','sRGB')
nt.links.new(bcr.outputs['Color'],bs.inputs['Base Color'])
nt.links.new(bcr.outputs['Alpha'],bs.inputs['Roughness'])
nmo=bitmap(nt,'Phone_Main_NMO.png','Non-Color')
sep=nt.nodes.new('ShaderNodeSeparateColor');nt.links.new(nmo.outputs['Color'],sep.inputs[0]);nt.links.new(sep.outputs[2],bs.inputs['Metallic'])
# Enfusion's blue NMO component stores metalness. Reconstruct the normal's blue component for the source scene.
nodes=nt.nodes
def calc(op,a,b=None):
    n=nodes.new("ShaderNodeMath");n.operation=op
    for i,val in enumerate((a,b)):
        if val is None:continue
        if isinstance(val,(float,int)):n.inputs[i].default_value=val
        else:nt.links.new(val,n.inputs[i])
    return n.outputs[0]
x=calc("SUBTRACT",calc("MULTIPLY",sep.outputs[0],2),1);y=calc("SUBTRACT",calc("MULTIPLY",sep.outputs[1],2),1)
zz=calc("SUBTRACT",1,calc("ADD",calc("MULTIPLY",x,x),calc("MULTIPLY",y,y)))
blue=calc("ADD",.5,calc("MULTIPLY",.5,calc("SQRT",calc("MAXIMUM",zz,0))))
rgb=nodes.new("ShaderNodeCombineColor")
nt.links.new(sep.outputs[0],rgb.inputs[0]);nt.links.new(sep.outputs[1],rgb.inputs[1]);nt.links.new(blue,rgb.inputs[2])
nm=nodes.new("ShaderNodeNormalMap");nt.links.new(rgb.outputs[0],nm.inputs["Color"]);nm.inputs['Strength'].default_value=.55;nt.links.new(nm.outputs[0],bs.inputs["Normal"])
main=bpy.data.materials['Phone_Main']
main.diffuse_color=(.055,.058,.06,1)
nt,bs=shader('Phone_Alpha');bcr=bitmap(nt,'Phone_Alpha_BCR.png','sRGB');opacity=bitmap(nt,'Phone_Alpha_Opacity.png','Non-Color')
nt.links.new(bcr.outputs[0],bs.inputs['Base Color']);nt.links.new(opacity.outputs[0],bs.inputs['Alpha']);nt.links.new(bcr.outputs['Alpha'],bs.inputs['Roughness'])
nt,bs=shader('Phone_Emission'); bcr=bitmap(nt,'Phone_Emission_BCR.png','sRGB');nt.links.new(bcr.outputs[0],bs.inputs['Base Color'])
bs.inputs["Roughness"].default_value=.14;bs.inputs["Coat Weight"].default_value=.35
for m in bpy.data.materials:
    if m.use_nodes:
        layers={}
        for n in m.node_tree.nodes:
            def distance(n,vis):
                if n in vis:return 0
                nexts=[link.to_node for out in n.outputs for link in out.links]
                return 0 if not nexts else 1+max(distance(nn,vis|{n}) for nn in nexts)
            col=distance(n,set());n.location=(-240*col, -190*layers.get(col,0));layers[col]=layers.get(col,0)+1
# Store the editor scene with valid locally resolved textures and the collider hidden only in the viewport.
bpy.data.objects['UCX_MobilePhone'].hide_set(True)
bpy.data.objects['UCX_MobilePhone'].hide_render=True
bpy.ops.wm.save_as_mainfile(filepath=str(art/"ATK_Handset.blend"))
# The product view shows the unpowered screen.
nt,bs=shader('Phone_Emission');bs.inputs['Base Color'].default_value=(.008,.016,.024,1);bs.inputs["Roughness"].default_value=.13;bs.inputs["Metallic"].default_value=.28;bs.inputs["Coat Weight"].default_value=.48
s=bpy.context.scene
body=bpy.data.objects["MobilePhone"]; case=bpy.data.objects['Handset shell and optics']
# Center each mesh instance at the same handset datum.
def pose(obj,center,rx,rz):
    obj.matrix_world=Matrix.Translation(Vector(center))@Matrix.Rotation(math.radians(rz),4,'Z')@Matrix.Rotation(math.radians(rx),4,'X')@Matrix.Translation(Vector((.0045,-.0245,-.014)))
for obj in (body,case):
    duplicate=obj.copy();s.collection.objects.link(duplicate);pose(duplicate,(.048,.008,.0755),93,-24)
    # Back towards the camera, with the handset top upwards.
    m=Matrix.Translation((-.047,.001,.076))@Matrix.Rotation(math.radians(24),4,'Z')@Matrix.Rotation(math.radians(90),4,'X')@Matrix.Rotation(math.pi,4,'Y')@Matrix.Translation(Vector((.0045,-.0245,-.014)))
    obj.matrix_world=m
floor_mat=bpy.data.materials.new('Studio slate');floor_mat.diffuse_color=(.105,.125,.146,1);floor_mat.use_nodes=True
pbs=floor_mat.node_tree.nodes['Principled BSDF'];pbs.inputs['Base Color'].default_value=(.105,.125,.146,1);pbs.inputs['Roughness'].default_value=.58
bpy.ops.mesh.primitive_plane_add(size=200,location=(0,0,-.00015));bpy.context.object.data.materials.append(floor_mat)
def area(name,pt,color,watts,width,height,target):
    data=bpy.data.lights.new(name,'AREA');data.energy=watts;data.color=color;data.shape='RECTANGLE';data.size=width;data.size_y=height
    ob=bpy.data.objects.new(name,data);s.collection.objects.link(ob);ob.location=pt;ob.rotation_euler=(Vector(target)-ob.location).to_track_quat('-Z','Y').to_euler()
area('Softbox',(-.18,-.21,.29),(1,.95,.9),2.6,.19,.28,(0,0,.065))
area('Long edge strip',(.14,.08,.23),(.76,.87,1),2.9,.05,.22,(0,0,.087))
area('Broad fill',(.16,-.19,.1),(.89,.94,1),1.2,.13,.22,(.01,0,.075))
area('Top strip',(-.09,.07,.23),(1,.84,.68),1.5,.15,.035,(0,0,.09))
s.world=bpy.data.worlds.new("Soft studio fill");s.world.use_nodes=True;s.world.node_tree.nodes["Background"].inputs[0].default_value=(.24,.27,.31,1);s.world.node_tree.nodes["Background"].inputs[1].default_value=.48
bpy.ops.object.camera_add(location=(.02,-.40,.168));cam=bpy.context.object;cam.rotation_euler=(Vector((0,.002,.071))-cam.location).to_track_quat('-Z','Y').to_euler();cam.data.type="ORTHO";cam.data.ortho_scale=.206;s.camera=cam
s.render.engine="CYCLES";s.cycles.samples=28;s.cycles.use_denoising=True;s.render.resolution_x=1180;s.render.resolution_y=992;s.render.resolution_percentage=100
s.render.threads_mode="FIXED";s.render.threads=5
s.render.filepath=str(root.parent/'Pubblicazione'/'Workshop'/'ATK_Handset_Studio.png');bpy.ops.render.render(write_still=True)

