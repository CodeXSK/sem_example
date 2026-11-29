Advanced Preset Browser 0.4.1 – SynthEdit 1.6 preset-source diagnostics
Based on uploaded AdvancedPresetBrowser16.zip. Existing module ID and pins 0–19 retained.

Default: Direct Host Presets = false. Connect existing SE Preset Browser as before.
Diagnostic alternative: set Direct Host Presets = true; disconnect Choice and Item List
from the factory browser (its save/load command controls may remain). The new module
uses the same hostConnect Program, ProgramNamesList and ProgramCategoriesList fields
as the official SDK PatchBrowser. Program IDs in this mode are zero-based host list
indices, as in the official PatchBrowser. Debug Preset List output exposes the raw
source and, in direct mode, category list. Connect to GUI text display.

No fabricated Init or disk IDs. If host lists are empty, this module cannot load
missing presets. Test exported VST3 in DAW, matching vendor/plugin directories.
Use native preset browser to confirm availability. Export project presets first.
No filesystem changes, scan, or direct file loading are performed by this module.
Factory/User grouping uses incoming category labels, not disk provenance.

Tests: four C++ parser/layout test executables and GUI syntax check against supplied
SDK passed on Linux. Windows/macOS binary build and SynthEdit runtime not tested.
