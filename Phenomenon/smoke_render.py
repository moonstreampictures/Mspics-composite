# SPDX-License-Identifier: GPL-2.0-or-later
# Executed only by the packaged NatronRenderer using its built-in 'app' API.
import os

directory = os.environ["PHENOMENON_SMOKE_DIR"]
reader = app.createReader(os.path.join(directory, "plate.png"))
if reader is None:
    raise RuntimeError("Could not create PNG reader")
for name, extension in (("SmokePng", "png"), ("SmokeExr", "exr")):
    writer = app.createWriter(os.path.join(directory, "render." + extension))
    if writer is None:
        raise RuntimeError("Could not create " + extension + " writer")
    writer.setScriptName(name)
    writer.getParam("formatType").setValue(0)
    writer.connectInput(0, reader)
