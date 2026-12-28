import sys
import bpy

argv = sys.argv
output_path = argv[argv.index("--") + 1]

bpy.ops.wm.obj_export(
    filepath=output_path,
    export_selected_objects=False,
    apply_modifiers=True,
    export_uv=True,
    export_normals=True,
    forward_axis="NEGATIVE_Z",
    up_axis="Y",
)