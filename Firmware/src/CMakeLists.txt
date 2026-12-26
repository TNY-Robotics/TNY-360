# This file was automatically generated for projects
# without default 'CMakeLists.txt' file.

FILE(GLOB_RECURSE app_sources ${CMAKE_SOURCE_DIR}/src/*.*)

# Port of build_version.py (PlatformIO pre-build script) for pure ESP-IDF builds.
# Injects FIRMWARE_VERSION from git describe, mirroring build_version.py logic.
# Note: this file is also parsed during ESP-IDF's early component expansion
# (cmake -P scripting mode), where add_compile_definitions() is unavailable,
# hence the CMAKE_BUILD_EARLY_EXPANSION guard.
if(NOT CMAKE_BUILD_EARLY_EXPANSION)
    execute_process(
        COMMAND git describe --tags --always --dirty
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
        OUTPUT_VARIABLE GIT_DESCRIBE_OUTPUT
        OUTPUT_STRIP_TRAILING_WHITESPACE
        ERROR_QUIET)
    if(NOT GIT_DESCRIBE_OUTPUT STREQUAL "")
        if(GIT_DESCRIBE_OUTPUT MATCHES "dev|dirty")
            set(FIRMWARE_VERSION "0.0.0")
        elseif(GIT_DESCRIBE_OUTPUT MATCHES "[0-9]+\\.[0-9]+\\.[0-9]+")
            string(REGEX MATCH "[0-9]+\\.[0-9]+\\.[0-9]+" FIRMWARE_VERSION "${GIT_DESCRIBE_OUTPUT}")
        else()
            set(FIRMWARE_VERSION "-.-.-")
        endif()
    else()
        set(FIRMWARE_VERSION "0.0.0")
    endif()
    message(STATUS "Firmware version set to: ${FIRMWARE_VERSION}")
    add_compile_definitions(FIRMWARE_VERSION="${FIRMWARE_VERSION}")
endif()

# Mirrors PlatformIO: include/ is on the include path (headers live there,
# sources include them relatively, e.g. "Robot.hpp" or "audio/AudioManager.hpp").
# Managed dependencies (esp32-camera, littlefs, arduinojson, esp_jpeg) are
# added automatically from idf_component.yml; here we list the built-in and
# local components whose headers the app uses.
idf_component_register(SRCS ${app_sources}
                       INCLUDE_DIRS "${CMAKE_SOURCE_DIR}/include"
                       EMBED_TXTFILES "certs/root_ca.pem" "data/safemode.html"
                       REQUIRES
                           arduinojson
                           QRCodeGen
                           esp_driver_gpio
                           esp_driver_i2c
                           esp_driver_i2s
                           esp_driver_gptimer
                           esp_driver_rmt
                           esp_driver_tsens
                           esp_adc
                           esp_http_server
                           esp_lcd
                           esp_https_ota
                           app_update
                           nvs_flash
                           esp_netif
                           esp_wifi
                           pca9685
                           ina219
                           mpu6050
                           lsm6ds3
                           sh1106)
