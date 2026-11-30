Advanced Preset Browser 0.4.15 — Close on GUI creation
Based on v0.4.14. Only PresetBrowserToggleGui changed in production code.
Use the GUI-only Preset Browser Toggle instead of any PatchMemory Bool for
visibility: Animation Position -> Image2 Animation Position; Value -> Show
Browser. Remove old wires to both of these pins. No change to Choice/Item List.
Do not connect a persistent parameter or another visibility driver in parallel.
The toggle ignores incoming initialization notifications until initialize(),
then explicitly publishes false and 0.0 (including when already zero), with
its existing recursion guard. After initialization, normal two-way GUI pin
updates resume. No changes to the browser's rendering/navigation, preset state,
41 pins, toggle pins, XML, module IDs, parser or audio engine. No timers.
This resets each newly created GUI instance. A host that hides and retains a
GUI instance without recreating it may not invoke initialize() on reopening;
the module has no dedicated editor-close notification in this SDK interface.
Project restoration into an already live GUI is likewise not a GUI init event.
A persistent external Show Browser source can still override the toggle; use
only the GUI-only bridge. Actual host event order needs Windows/macOS tests.
Validation: all 15 existing portable tests and a new test using the real Toggle
with a simulated IMpUserInterfaceHost2 passed Clang ASan/UBSan on Linux.
GCC and Clang C++17 syntax checks with supplied SDK, NOMINMAX and small=char
passed. No native Windows/macOS build or real SynthEdit/DAW test performed.
To run the new test separately (Linux, from this folder, SDK=se_sdk3 directory):
clang++ -std=c++17 -DNOMINMAX -I "$SDK" -fsanitize=address,undefined -g tests/test_toggle_lifecycle_sdk.cpp "$SDK/mp_sdk_gui.cpp" "$SDK/mp_sdk_common.cpp" "$SDK/it_enum_list.cpp" -o test_toggle && ./test_toggle
Keep v0.4.14 as a backup.
