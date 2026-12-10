# Core logic, shared by the app and the tests.
qt_add_library(cluster_core STATIC
    core/Version.h core/Version.cpp
    core/Units.h core/Units.cpp
    core/GearEstimator.h core/GearEstimator.cpp
    core/Settings.h core/Settings.cpp
    core/Strings.h core/Strings.cpp
    core/ThemeRegistry.h core/ThemeRegistry.cpp
    core/Buttons.h
    core/LongPressDetector.h core/LongPressDetector.cpp
    core/MenuController.h core/MenuController.cpp
    core/AppController.h core/AppController.cpp
    core/ClusterApp.h core/ClusterApp.cpp
    sim/KeyboardInput.h sim/KeyboardInput.cpp
    sim/SimulatorSource.h sim/SimulatorSource.cpp
    core/VehicleState.h core/VehicleState.cpp
)
qt_add_resources(cluster_core "i18n" PREFIX "/" FILES i18n/en.json i18n/bg.json)
target_include_directories(cluster_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_definitions(cluster_core PUBLIC CLUSTER_VERSION="${PROJECT_VERSION}")
target_link_libraries(cluster_core PUBLIC Qt6::Core Qt6::Gui Qt6::Qml Qt6::Quick)

qt_add_executable(cluster main.cpp)
set_target_properties(cluster PROPERTIES
    MACOSX_BUNDLE ON
    WIN32_EXECUTABLE ON
    MACOSX_BUNDLE_GUI_IDENTIFIER com.e46cluster.app
)
target_link_libraries(cluster PRIVATE cluster_core cluster_qmlplugin Qt6::Quick Qt6::QuickControls2)
if(CLUSTER_SIMULATOR)
    target_compile_definitions(cluster PRIVATE CLUSTER_SIMULATOR=1)
endif()

# Themes live on disk next to the executable (inside the bundle on macOS).
if(APPLE)
    set(CLUSTER_THEMES_OUT "$<TARGET_BUNDLE_CONTENT_DIR:cluster>/Resources/themes")
else()
    set(CLUSTER_THEMES_OUT "$<TARGET_FILE_DIR:cluster>/themes")
endif()
add_custom_command(TARGET cluster POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory ${PROJECT_SOURCE_DIR}/themes ${CLUSTER_THEMES_OUT}
    COMMENT "Copying themes")

# Install: macOS -> cluster.app (themes already inside), others -> bin/cluster + bin/themes.
install(TARGETS cluster
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
if(NOT APPLE)
    install(DIRECTORY ${PROJECT_SOURCE_DIR}/themes/ DESTINATION ${CMAKE_INSTALL_BINDIR}/themes)
endif()

# Bundle Qt next to the app (macdeployqt / windeployqt) so it runs on machines without Qt.
# All QML lives in qml/, not app/, so the deploy tools must be told where to scan for imports.
if((APPLE OR WIN32) AND Qt6_VERSION VERSION_GREATER_EQUAL 6.7)
    if(APPLE)
        set(cluster_qmldir_option "-qmldir=${PROJECT_SOURCE_DIR}/qml")
    else()
        set(cluster_qmldir_option --qmldir "${PROJECT_SOURCE_DIR}/qml")
    endif()
    qt_generate_deploy_qml_app_script(
        TARGET cluster
        OUTPUT_SCRIPT cluster_deploy_script
        NO_UNSUPPORTED_PLATFORM_ERROR
        DEPLOY_TOOL_OPTIONS ${cluster_qmldir_option})
    install(SCRIPT ${cluster_deploy_script})
endif()
