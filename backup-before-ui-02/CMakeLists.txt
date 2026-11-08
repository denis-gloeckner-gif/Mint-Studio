cmake_minimum_required(VERSION 3.22)

project(MintStudio VERSION 0.1.0 LANGUAGES C CXX)

include(FetchContent)

FetchContent_Declare(
    JUCE
    SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/JUCE"
)

FetchContent_MakeAvailable(JUCE)

juce_add_gui_app(MintStudio
    PRODUCT_NAME "MintStudio"
    COMPANY_NAME "MintStudio"
)

target_sources(MintStudio PRIVATE
    Source/Main.cpp
)

target_compile_features(MintStudio PRIVATE cxx_std_17)

target_compile_definitions(MintStudio PRIVATE
    JUCE_PLUGINHOST_VST3=1
    JUCE_USE_CURL=0
    JUCE_WEB_BROWSER=0
)

target_link_libraries(MintStudio PRIVATE
    juce::juce_audio_utils
    juce::juce_audio_processors
    juce::juce_audio_devices
    juce::juce_recommended_config_flags
    juce::juce_recommended_warning_flags
)

install(TARGETS MintStudio DESTINATION bin)

set(CPACK_PACKAGE_NAME "mintstudio")
set(CPACK_PACKAGE_VERSION "0.1.0")
set(CPACK_PACKAGE_CONTACT "MintStudio")
set(CPACK_GENERATOR "DEB")

include(CPack)
