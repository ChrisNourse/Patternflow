import bpy, json, math, sys, re
from mathutils import Vector
from bpy_extras.object_utils import world_to_camera_view
D = r"C:/Users/Chris/AppData/Local/Temp/claude/c54510b8960bd627/3e56fde0-6866-4ac7-b49a-3a5267a9c412/scratchpad/blender/"
argv = sys.argv[sys.argv.index("--")+1:] if "--" in sys.argv else []
only = argv[0].split(",") if argv else None
scale = float(argv[1]) if len(argv) > 1 else 1.0

bpy.ops.wm.read_factory_settings(use_empty=True)
bpy.ops.import_scene.gltf(filepath=D+"assembly.glb")
sc = bpy.context.scene
occ = {o.name: o for o in sc.objects if o.type == "EMPTY" and o.parent and o.parent.name == "assembly"}
home = {n: o.location.copy() for n, o in occ.items()}
bpy.context.view_layer.update()
RINV = bpy.data.objects["assembly"].matrix_world.to_3x3().inverted()

# ---------- materials
def mat(name, color, rough=0.5, metal=0.0, emit=0.0, spec=0.5):
    m = bpy.data.materials.new(name); m.use_nodes = True
    b = m.node_tree.nodes["Principled BSDF"]
    c = [((int(color[i:i+2], 16)/255.0) ** 2.2) for i in (1, 3, 5)] + [1]
    b.inputs["Base Color"].default_value = c
    b.inputs["Roughness"].default_value = rough
    b.inputs["Metallic"].default_value = metal
    b.inputs["Specular"].default_value = spec
    if emit:
        b.inputs["Emission"].default_value = c
        b.inputs["Emission Strength"].default_value = emit
    return m
M = {
 "shell": mat("printed_shell", "#2f3640", 0.6, 0.0, 0.0, 0.3), "cover": mat("printed_cover", "#4d5764", 0.6, 0.0, 0.0, 0.3),
 "knob": mat("knob", "#eef1f4", 0.35), "glow": mat("glow_ring", "#59e6ff", 0.3, 0.0, 2.6), "stainless": mat("stainless", "#d6d9dc", 0.28, 1.0),
 "brass": mat("brass", "#c8a24a", 0.3, 1.0), "zinc": mat("zinc", "#c9ced4", 0.3, 1.0),
 "rubber": mat("rubber", "#0c0c0d", 0.9), "pcb": mat("pcb", "#101418", 0.45), "ledface": mat("led_face", "#030304", 0.55, 0.0, 0.0, 0.2),
 "panelshell": mat("panel_shell", "#23272d", 0.7), "conn": mat("connector", "#0b0b0c", 0.5), "green": mat("terminal", "#1f7a3e", 0.5),
 "encblue": mat("enc_body", "#2a5aa0", 0.45), "white": mat("white_plastic", "#f2f2ef", 0.3), "red": mat("red_plastic", "#d3202a", 0.18),
 "shaft": mat("shaft", "#e8ecef", 0.25), "can": mat("can", "#b8bdc3", 0.3, 1.0), "cream": mat("cream", "#e6e1d2", 0.5),
}
def pick(o):
    n = o.name.split(".")[0]; p = o.parent.name
    if p.startswith(("display_frame", "control_tower", "left_foot")): return M["shell"]
    if p.startswith("tower_rear_cover"): return M["cover"]
    if p.startswith("knob"): return M["knob"]
    if p.startswith("glow_ring"): return M["glow"]
    if p.startswith("display_demo_pattern"): return None
    if p.startswith(("panel_screw", "joint_screw", "foot_screw", "cover_screw", "usb_screw")): return M["stainless"]
    if p.startswith("usb_c_panel_mount"): return M["zinc"] if n.startswith(("nut", "usb_c_port")) else M["conn"]
    if n.startswith("insert") or n.startswith("m3_insert") or n.startswith("power_post"): return M["brass"]
    if n.startswith(("washer", "nut", "bushing", "terminal_")): return M["zinc"]
    if n.startswith("bumper") or n.startswith("velcro"): return M["rubber"]
    if n.startswith("pcb"): return M["pcb"]
    if n == "led_face": return M["ledface"]
    if n in ("back_shell", "locating_pin_a", "locating_pin_b"): return M["panelshell"]
    if n in ("hub75_in", "hub75_out", "hub75_socket", "microswitch"): return M["conn"]
    if n == "power_terminal": return M["green"]
    if n.startswith("enc_body"): return M["encblue"]
    if n in ("bezel", "housing"): return M["white"]
    if n == "plunger": return M["red"]
    if n.startswith("shaft"): return M["shaft"]
    if n in ("esp32_s3_module", "usb_c"): return M["can"]
    if n.startswith("qt_"): return M["cream"]
    return None
for o in sc.objects:
    if o.type != "MESH": continue
    m = pick(o)
    if m is not None:
        o.data.materials.clear(); o.data.materials.append(m)
    elif o.parent.name.startswith("display_demo_pattern"):
        for mm in o.data.materials:
            b = mm.node_tree.nodes.get("Principled BSDF")
            if b and b.inputs["Emission Strength"].default_value < 0.1:
                b.inputs["Emission"].default_value = b.inputs["Base Color"].default_value
                b.inputs["Emission Strength"].default_value = 1.6
    if o.parent.name.startswith(("display_frame", "control_tower", "left_foot", "tower_rear_cover", "knob")):
        for p in o.data.polygons: p.use_smooth = True
        o.data.use_auto_smooth = True; o.data.auto_smooth_angle = math.radians(35)

# ---------- world, lights, floor
w = bpy.data.worlds.new("w"); sc.world = w; w.use_nodes = True
bg = w.node_tree.nodes["Background"]; bg.inputs[0].default_value = (0.93, 0.94, 0.96, 1); bg.inputs[1].default_value = 0.55
def area(name, loc, size, power):
    l = bpy.data.lights.new(name, "AREA"); l.size = size; l.energy = power
    o = bpy.data.objects.new(name, l); sc.collection.objects.link(o); o.location = loc
    return o
bpy.ops.mesh.primitive_plane_add(size=20); floor = bpy.context.active_object
floor.is_shadow_catcher = True
cam_d = bpy.data.cameras.new("cam"); cam = bpy.data.objects.new("cam", cam_d); sc.collection.objects.link(cam); sc.camera = cam
cam_d.sensor_fit = "HORIZONTAL"; cam_d.clip_start = 0.01; cam_d.clip_end = 50

sc.render.engine = "CYCLES"
sc.cycles.samples = 160; sc.cycles.use_denoising = True
try:
    prefs = bpy.context.preferences.addons["cycles"].preferences
    for t in ("OPTIX", "CUDA"):
        try:
            prefs.compute_device_type = t; prefs.get_devices()
            if any(d.type == t for d in prefs.devices):
                for d in prefs.devices: d.use = (d.type == t)
                sc.cycles.device = "GPU"; print("GPU", t); break
        except Exception as e:
            pass
except Exception as e:
    print("cpu", e)
sc.view_settings.view_transform = "Filmic"; sc.view_settings.look = "Medium High Contrast"
sc.render.film_transparent = False
sc.render.image_settings.file_format = "PNG"

def visible_meshes():
    return [o for o in sc.objects if o.type == "MESH" and o is not floor and not o.hide_render]
def pts():
    out = []
    for o in visible_meshes():
        mw = o.matrix_world
        out += [mw @ Vector(c) for c in o.bound_box]
    return out
def frame(direction, lens_angle=0.36, width=2400, margin=1.05, amin=1.15, amax=2.4):
    bpy.context.view_layer.update()
    P = pts(); d = Vector(direction).normalized()          # from scene toward camera
    f = -d; right = f.cross(Vector((0, 0, 1))).normalized(); up = right.cross(f).normalized()
    xs = [p.dot(right) for p in P]; ys = [p.dot(up) for p in P]
    cx = (min(xs)+max(xs))/2; cy = (min(ys)+max(ys))/2
    zs = [p.dot(f) for p in P]; cz = (min(zs)+max(zs))/2
    centre = right*cx + up*cy + f*cz
    aspect = max(amin, min(amax, (max(xs)-min(xs))/(max(ys)-min(ys))))
    W = int(width*scale); H = int(W/aspect)
    hx = lens_angle/2; hy = math.atan(math.tan(hx)*H/W)
    for _ in range(6):
        t = 0
        for p in P:
            q = p - centre; z = q.dot(f)
            t = max(t, abs(q.dot(right))/math.tan(hx) - z, abs(q.dot(up))/math.tan(hy) - z)
        cam.location = centre - f*t*margin
        cam.rotation_euler = f.to_track_quat("-Z", "Y").to_euler(); cam_d.angle = lens_angle
        sc.render.resolution_x = W; sc.render.resolution_y = H
        bpy.context.view_layer.update()
        uv = [world_to_camera_view(sc, cam, p) for p in P]
        ux = (min(u.x for u in uv)+max(u.x for u in uv))/2 - 0.5; uy = (min(u.y for u in uv)+max(u.y for u in uv))/2 - 0.5
        dist = t*margin
        centre = centre + right*(ux*2*dist*math.tan(hx)) + up*(uy*2*dist*math.tan(hy))
    floor.location = (0, 0, min(p.z for p in P) - 0.0005)

def set_explode(moves):
    for n, o in occ.items():
        o.location = home[n] + RINV @ (Vector(moves.get(n, (0, 0, 0)))*0.001)
def hide(names, h=True):
    for n in names:
        for c in occ[n].children: c.hide_render = h

TX = 120
RULES = [("led_panel", (0, -150, 0)), ("display_demo_pattern", (0, -150, 0)), ("matrixportal", (0, -95, 135)), ("velcro_pad", (0, -125, 135)), ("panel_screw", (0, 60, 0)),
 ("control_tower", (TX, 0, 0)), ("tower_rear_cover", (TX, 150, 0)), ("cover_screw", (TX, 195, 0)), ("usb_screw", (TX, 195, 0)), ("usb_c_panel_mount", (TX, 118, 0)),
 ("quad_encoder", (TX, 105, 0)), ("encoder_nut_washer", (TX, -32, 0)), ("sanwa", (TX, 0, 75)), ("joint_screw", (0, 70, 0)),
 ("Bumpers 10 mm - tower", (TX, 0, -35)), ("left_foot", (-40, 0, -110)), ("foot_screw", (-40, 0, -165)), ("Bumpers 10 mm - foot", (-40, 0, -145)), ("knob", (TX, -70, 0))]
REAR_FOOT = {"left_foot": (0, 0, -45), "foot_screw": (0, 0, -85), "Bumpers 10 mm - foot": (0, 0, -72)}
def ex_moves(rear):
    out = {}
    for n in occ:
        mv = (0, 0, 0)
        m = re.match(r"m3_heatset_insert:(\d+)", n)
        if m:
            i = int(m.group(1))
            mv = (TX, 55, 0) if i <= 2 else (((0, 0, -20) if rear else (-20, 0, -50)) if i <= 4 else (TX, 35, 0))
        else:
            for pre, v in RULES:
                if n.startswith(pre):
                    mv = REAR_FOOT.get(pre, v) if rear else v
                    break
        out[n] = mv
    return out
CALL = [("display_frame:1", 1), ("led_panel:1", 2), ("matrixportal_s3:1", 3), ("control_tower:1", 4), ("tower_rear_cover:1", 5),
 ("left_foot:1", 6), ("knob:1", 7), ("quad_encoder_5752:1", 8), ("sanwa_obsf30:1", 9), ("encoder_nut_washer_m7:1", 10), ("usb_c_panel_mount:1", 11), ("velcro_pad:1", 18),
 ("panel_screw_1:1", 12), ("joint_screw_1:1", 17), ("foot_screw_1:1", 13), ("cover_screw_1:1", 14), ("usb_screw_1:1", 14),
 ("m3_heatset_insert:1", 15), ("m3_heatset_insert:3", 15), ("m3_heatset_insert:5", 15),
 ("Bumpers 10 mm - tower (4):1", 16), ("Bumpers 10 mm - foot (2):1", 16)]
COVER = [n for n in occ if n.startswith(("tower_rear_cover", "cover_screw", "usb_screw", "usb_c_panel_mount"))]
key = area("key", (-0.9, -1.5, 1.4), 1.6, 75); fill = area("fill", (1.5, -0.6, 0.7), 1.8, 22); rim = area("rim", (0.5, 1.6, 1.2), 1.6, 45)
SHOTS = {
 "hero":           dict(ex=False, hide=[], d=(0.85, -1.0, 0.38)),
 "rear":           dict(ex=False, hide=[], d=(-0.75, 1.0, 0.38), lights="rear"),
 "service-access": dict(ex=False, hide=COVER, d=(0.72, 1.0, 0.34), lights="rear"),
 "exploded-front": dict(ex=True, hide=[], d=(0.95, -1.0, 0.55)),
 "exploded-rear":  dict(ex=True, hide=[], d=(-0.85, 1.0, 0.55), lights="rear", rear=True),
}
for name, s in SHOTS.items():
    if only and name not in only: continue
    set_explode(ex_moves(s.get("rear", False)) if s["ex"] else {})
    hide(list(occ), False); hide(s["hide"], True)
    if s.get("lights") == "rear":
        key.location = (0.9, 1.5, 1.4); fill.location = (-1.5, 0.6, 0.7); rim.location = (-0.5, -1.6, 1.2)
    else:
        key.location = (-0.9, -1.5, 1.4); fill.location = (1.5, -0.6, 0.7); rim.location = (0.5, 1.6, 1.2)
    for l in (key, fill, rim):
        dv = Vector((0.03, 0.03, 0.09)) - Vector(l.location); l.rotation_euler = dv.to_track_quat("-Z", "Y").to_euler()
    frame(s["d"])
    sc.render.filepath = D + name + ".png"
    bpy.ops.render.render(write_still=True)
    if s["ex"]:
        out = []
        for n, num in CALL:
            ch = [c for c in occ[n].children if c.type == "MESH"]
            P = [c.matrix_world @ Vector(b) for c in ch for b in c.bound_box]
            ctr = sum(P, Vector())/len(P)
            uv = world_to_camera_view(sc, cam, ctr)
            us = [world_to_camera_view(sc, cam, p) for p in P]
            A = [ch[0].matrix_world @ Vector(b) for b in ch[0].bound_box]; au = world_to_camera_view(sc, cam, sum(A, Vector())/len(A))
            out.append(dict(name=n, num=num, ax=au.x, ay=1-au.y, x=uv.x, y=1-uv.y, x0=min(u.x for u in us), x1=max(u.x for u in us), y0=1-max(u.y for u in us), y1=1-min(u.y for u in us)))
        json.dump(dict(w=sc.render.resolution_x, h=sc.render.resolution_y, items=out), open(D+name+".json", "w"))
    print("DONE", name, sc.render.resolution_x, sc.render.resolution_y)
