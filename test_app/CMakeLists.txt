cmake_minimum_required(VERSION 3.16)

# Set the components directory to point back to the main project
set(EXTRA_COMPONENT_DIRS "../components")
set(TEST_COMPONENTS "processing_logic")
include($ENV{IDF_PATH}/tools/cmake/project.cmake)
idf_build_set_property(MINIMAL_BUILD ON)
project(test_app)
