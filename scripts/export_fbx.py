import sys
import bpy

argv = sys.argv
output_path = argv[argv.index("--") + 1]

bpy.ops.export_scene.fbx(
    filepath=output_path,
    use_selection=False,
    use_mesh_modifiers=True,
    apply_unit_scale=True,
    apply_scale_options="FBX_SCALE_ALL",
    axis_forward="-Z",
    axis_up="Y",
)