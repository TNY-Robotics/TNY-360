cmake_minimum_required(VERSION 3.16.0)

# Pure ESP-IDF build: the application lives in src/ (PlatformIO convention),
# which IDF does not auto-detect (only main/ and components/ are).
# lib/ holds PlatformIO libraries (QRCodeGen); each has a CMakeLists.txt so
# the pure ESP-IDF build registers them as components too.
set(EXTRA_COMPONENT_DIRS "${CMAKE_CURRENT_LIST_DIR}/src" "${CMAKE_CURRENT_LIST_DIR}/lib")

include($ENV{IDF_PATH}/tools/cmake/project.cmake)

project(Firmware)

# Mirror of PlatformIO's buildfs step: build the LittleFS image for the
# "storage" partition from data/ (web dashboard assets copied there by
# copy_web_assets.py). The littlefs managed component provides
# littlefs_create_partition_image() via its project_include.cmake.
# Skipped when data/ is absent (web dashboard unavailable; the firmware
# formats the partition at runtime and falls back to safe mode).
if(EXISTS "${CMAKE_CURRENT_LIST_DIR}/data")
    littlefs_create_partition_image(storage "${CMAKE_CURRENT_LIST_DIR}/data" FLASH_IN_PROJECT)
else()
    message(STATUS "data/ folder not found: skipping LittleFS 'storage' image (web dashboard unavailable). Run copy_web_assets.py first if you need it.")
endif()