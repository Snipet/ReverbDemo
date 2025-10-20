cmake_minimum_required(VERSION 3.10)
project(IPlugEffectEmbeddedFiles)

set(VISAGE_DIR "C:/Users/seant/Documents/Projects/audio/iPlug2/ThirdParty/visage")
include(${VISAGE_DIR}/visage_file_embed/CMakeLists.txt)
include(${VISAGE_DIR}/visage_graphics/embedded.cmake)
include(${VISAGE_DIR}/visage_file_embed/embed_file.cmake)
# Define variables
set(ORIGINAL_FILE "${CMAKE_SOURCE_DIR}/assets/Montserrat-Light.ttf")
set(DEST_FILE "${CMAKE_BINARY_DIR}/monterrat.h")
set(VAR_NAMESPACE "EmbeddedAssets")

include("C:/Users/seant/Documents/Projects/audio/iPlug2/ThirdParty/visage/visage_file_embed/embed_file.cmake")