cmake_minimum_required(VERSION 3.19)

project(StrongestHarmonicEQ)

build_gmpi_plugin(
    PROJECT_NAME ${PROJECT_NAME}
    HAS_DSP
    SOURCE_FILES
        StrongestHarmonicEQ.cpp
        StrongestPeakEngine.h
        HarmonicIsolator.h
)

if(MSVC)
  target_compile_options(${PROJECT_NAME} PRIVATE $<$<COMPILE_LANGUAGE:CXX>:/fp:precise>)
elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  target_compile_options(${PROJECT_NAME} PRIVATE $<$<COMPILE_LANGUAGE:CXX>:-fno-fast-math>)
endif()
