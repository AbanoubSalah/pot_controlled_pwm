cmake_minimum_required(VERSION 3.16)

idf_component_register(SRCS "test_processing_logic.c"
    INCLUDE_DIRS "."
    REQUIRES unity processing_logic)