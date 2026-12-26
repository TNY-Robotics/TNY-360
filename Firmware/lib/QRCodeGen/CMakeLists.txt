# ESP-IDF component wrapper around the PlatformIO library lib/QRCodeGen.
# PlatformIO auto-detects libraries under lib/ and ignores this file,
# while the pure ESP-IDF build picks it up via EXTRA_COMPONENT_DIRS in the
# top-level CMakeLists.txt.
idf_component_register(SRCS "src/qrcodegen.cpp"
                       INCLUDE_DIRS "src")