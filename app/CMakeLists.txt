include(FetchContent)
# CI passes its run number; local builds stay 0 and never update themselves.
set(RK_BUILD_NUMBER "0" CACHE STRING "Build number (CI run number) for updates")

juce_add_gui_app(RaumklangApp
    PRODUCT_NAME "Raumklang"
    COMPANY_NAME "Raumklang"
    BUNDLE_ID "io.github.benjaminjmueller.raumklang"
    VERSION ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}.${RK_BUILD_NUMBER}
    ICON_BIG "${CMAKE_SOURCE_DIR}/packaging/icon/icon.png"
    MICROPHONE_PERMISSION_ENABLED TRUE
    MICROPHONE_PERMISSION_TEXT "Raumklang verteilt die Eingänge deines Audio-Interfaces auf die Lautsprecher."
    HARDENED_RUNTIME_ENABLED TRUE
    HARDENED_RUNTIME_OPTIONS com.apple.security.device.audio-input)

# App icon for the "Über Raumklang" window.
# Two measured dummy heads ship inside the app, so measured HRTFs work without a download or
# a file of one's own: MIT KEMAR (1.2 MB, from libmysofa's sources) and the Neumann KU 100
# of TH Köln (3.4 MB, unchanged, see THIRD_PARTY_NOTICES.md).
FetchContent_GetProperties(mysofa SOURCE_DIR RK_MYSOFA_ROOT)
juce_add_binary_data(rk_app_data NAMESPACE RkAppData HEADER_NAME RkAppData.h SOURCES
    ${CMAKE_SOURCE_DIR}/packaging/icon/icon.png
    ${RK_MYSOFA_ROOT}/share/MIT_KEMAR_normal_pinna.sofa
    ${CMAKE_SOURCE_DIR}/shared/hrtf/HRIR_L2702.sofa)
target_link_libraries(RaumklangApp PRIVATE rk_app_data)

target_sources(RaumklangApp PRIVATE Main.cpp MainComponent.cpp AudioHost.cpp Calibration.cpp MicPermission.cpp MacSystem.cpp Updater.cpp PluginInstaller.cpp WindowFrame.cpp HelpTopics.cpp)
if(APPLE)
    target_sources(RaumklangApp PRIVATE MicPermission.mm MacSystem.mm)
    target_link_libraries(RaumklangApp PRIVATE "-framework AVFoundation" "-framework AppKit")
endif()
if(WIN32)
    target_link_libraries(RaumklangApp PRIVATE dwmapi)
endif()
target_compile_definitions(RaumklangApp PRIVATE
    # ASIO on Windows: every channel of multichannel interfaces (RME, MOTU, Focusrite …), not only
    # the stereo pairs that their WDM drivers show. JUCE ships the headers of the ASIO SDK, which
    # Steinberg licenses under GPLv3 among others, so they fit Raumklang's AGPLv3.
    JUCE_ASIO=1
    RK_BUILD_NUMBER=${RK_BUILD_NUMBER}
    JUCE_APPLICATION_NAME_STRING="$<TARGET_PROPERTY:RaumklangApp,JUCE_PRODUCT_NAME>"
    JUCE_APPLICATION_VERSION_STRING="$<TARGET_PROPERTY:RaumklangApp,JUCE_VERSION>")
target_link_libraries(RaumklangApp PRIVATE
    rk_shared rk_juce_defaults
    juce::juce_audio_utils juce::juce_audio_devices juce::juce_gui_extra juce::juce_cryptography
    juce::juce_recommended_config_flags juce::juce_recommended_lto_flags rk_warnings)
