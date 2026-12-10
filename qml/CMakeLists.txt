# QML module "Cluster": the shell, shared components and built-in fallback.
qt_add_library(cluster_qml STATIC)
qt_add_qml_module(cluster_qml
    URI Cluster
    VERSION 1.0
    RESOURCE_PREFIX /qt/qml
    OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/Cluster
    QML_FILES
        Main.qml
        MenuOverlay.qml
        FallbackTheme.qml
        SimulatorPanel.qml
        components/CarPlayView.qml
        components/WarningStrip.qml
        components/GearIndicator.qml
        components/RoundGauge.qml
        components/Lamps.qml
        components/BarGauge.qml
)
