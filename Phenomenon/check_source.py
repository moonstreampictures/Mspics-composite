#!/usr/bin/env python3
"""Fast cross-platform guard for the first release's source identity and native packaging."""
# SPDX-License-Identifier: GPL-2.0-or-later
import pathlib
import plistlib
import re

root = pathlib.Path(__file__).resolve().parents[1]
brand = (root / "Global/PhenomenonBrand.h").read_text()
name = re.search(r'^#define PHENOMENON_DISPLAY_NAME "([^"]+)"$', brand, re.M).group(1)
version = re.search(r'^#define PHENOMENON_VERSION "([^"]+)"$', brand, re.M).group(1)
cmake = (root / "App/CMakeLists.txt").read_text()
for value in (
    f'set(NATRON_BUNDLE_DISPLAY_NAME "{name}")',
    f'set(NATRON_BUNDLE_VERSION "{version}")',
    'set(NATRON_BUNDLE_IDENTIFIER "com.moonstreampictures.phenomenon")',
    'set(NATRON_BUNDLE_EXECUTABLE Natron)',
):
    assert value in cmake, value
plist = plistlib.loads((root / "App/NatronInfo.plist.in").read_bytes())
assert plist["CFBundleName"] == "@NATRON_BUNDLE_DISPLAY_NAME@"
assert plist["CFBundleDisplayName"] == "@NATRON_BUNDLE_DISPLAY_NAME@"
assert plist["CFBundleExecutable"] == "@NATRON_BUNDLE_EXECUTABLE@"
assert [x["CFBundleTypeExtensions"][0] for x in plist["CFBundleDocumentTypes"]] == ["ntp", "nps", "nl"]
assert f"APP_NAME={name}" in (root / "tools/jenkins/build-OSX-installer.sh").read_text()
assert "NATRON_BUILD_SOURCE_URL" in (root / "tools/tart/build-dmg.sh").read_text()
assert "setApplicationDisplayName" in (root / "Gui/GuiApplicationManager10.cpp").read_text()
assert "PHENOMENON_DISPLAY_NAME" in (root / "Gui/SplashScreen.cpp").read_text()
assert "PHENOMENON_VERSION" in (root / "Gui/AboutWindow.cpp").read_text()
# Retain actual Natron ABI/version instead of relabeling the engine as version 0.1.
assert '#define NATRON_APPLICATION_NAME "Natron"' in (root / "Global/Macros.h").read_text()
print(f"{name} {version}: source branding / packaging consistency checks passed.")
