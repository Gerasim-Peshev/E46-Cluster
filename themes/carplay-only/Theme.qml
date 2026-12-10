import QtQuick
import Cluster

// Theme 2: CarPlay on the whole screen above the black strip.
Item {
    width: 1920
    height: 720

    CarPlayView {
        objectName: "carPlayView"
        width: parent.width
        height: parent.height - strip.height
    }
    WarningStrip {
        id: strip
        anchors.bottom: parent.bottom
        width: parent.width
    }
}
