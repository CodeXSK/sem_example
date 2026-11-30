cmake_minimum_required(VERSION 3.15)
project(AdvancedPresetBrowser)
build_gmpi_plugin(PROJECT_NAME ${PROJECT_NAME} HAS_GUI SOURCE_FILES SafeMenuGraphics.h OutsideClickLayer.h CheckedGuiPins.h AdvancedPresetBrowserGui.cpp PresetRows.h PresetDisplay.h PresetFolderIcon.h SafePresetInput.h PresetLayout.h PresetDirection.h PresetSidebar.h PresetViewState.h PresetListFacts.h ${se_sdk_folder}/it_enum_list.cpp)

target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_17)

if(WIN32)
  target_compile_definitions(${PROJECT_NAME} PRIVATE NOMINMAX)
endif()

if(MSVC)
  target_compile_options(${PROJECT_NAME} PRIVATE $<$<COMPILE_LANGUAGE:CXX>:/fp:precise>)
elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  target_compile_options(${PROJECT_NAME} PRIVATE $<$<COMPILE_LANGUAGE:CXX>:-fno-fast-math>)
endif()
