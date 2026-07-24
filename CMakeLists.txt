cmake_minimum_required(VERSION 3.22)

# Thurman Plate - CMake build (macOS AU/VST3 + Windows VST3).
# Does not replace the Projucer / Visual Studio workflow on Windows.
# Prefer this path for GitHub Actions macOS builds.

project(ThurmanPlate VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# -----------------------------------------------------------------------------
# JUCE location
#   1) -DJUCE_PATH=... to a local checkout (e.g. ~/Downloads/JUCE)
#   2) else FetchContent from GitHub (CI default)
# -----------------------------------------------------------------------------
set(JUCE_PATH "" CACHE PATH "Path to a local JUCE checkout (optional)")

if(JUCE_PATH AND EXISTS "${JUCE_PATH}/CMakeLists.txt")
    message(STATUS "Using local JUCE at ${JUCE_PATH}")
    add_subdirectory("${JUCE_PATH}" JUCE)
else()
    message(STATUS "Fetching JUCE via FetchContent")
    include(FetchContent)
    FetchContent_Declare(
        JUCE
        GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
        GIT_TAG        8.0.6
        GIT_SHALLOW    TRUE
    )
    FetchContent_MakeAvailable(JUCE)
endif()

# -----------------------------------------------------------------------------
# Formats: AU is macOS-only; Windows keeps VST3 (+ Standalone for local tests)
# -----------------------------------------------------------------------------
if(APPLE)
    set(THURMAN_FORMATS AU VST3 Standalone)
else()
    set(THURMAN_FORMATS VST3 Standalone)
endif()

# Manufacturer / plugin codes must stay identical to the Projucer Windows build
# (pluginManufacturerCode "Tas ", pluginCode "ThPl").
juce_add_plugin(ThurmanPlate
    COMPANY_NAME "Tas"
    BUNDLE_ID "com.thurman.plate"
    PLUGIN_MANUFACTURER_CODE "Tas "
    PLUGIN_CODE ThPl
    FORMATS ${THURMAN_FORMATS}
    PRODUCT_NAME "Thurman Plate"
    PLUGIN_NAME "Thurman Plate"
    PLUGIN_DESC "Texas BBQ character plate reverb"
    PLUGIN_MANUFACTURER "Tas"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
    VST3_CATEGORIES Fx Reverb
    AU_MAIN_TYPE kAudioUnitType_Effect
    NEEDS_WEB_BROWSER FALSE
    NEEDS_CURL FALSE
)

juce_generate_juce_header(ThurmanPlate)

target_sources(ThurmanPlate
    PRIVATE
        Source/PluginProcessor.cpp
        Source/PluginEditor.cpp
        Source/PluginProcessor.h
        Source/PluginEditor.h
        Source/ThurmanBrand.h
)

target_compile_definitions(ThurmanPlate
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
        JUCE_STRICT_REFCOUNTEDPOINTER=1
)

target_link_libraries(ThurmanPlate
    PRIVATE
        juce::juce_audio_utils
        juce::juce_dsp
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)
