import QtQuick
import Cluster

Window {
    id: window
    width: 1440
    height: 540
    visible: true
    color: "black"
    title: "E46 Cluster"

    // Logical screen is always 1920x720, scaled to fit the window.
    Item {
        id: screen
        objectName: "screen"
        width: 1920
        height: 720
        anchors.centerIn: parent
        scale: Math.min(window.width / width, window.height / height)
        clip: true

        Loader {
            id: themeLoader
            objectName: "themeLoader"
            anchors.fill: parent
            visible: !app.carPlayOnly
            source: app.themeUrl
            // A broken theme hands over to another theme, finally the built-in fallback.
            onStatusChanged: if (status === Loader.Error) Qt.callLater(app.themeFailed)
        }

        Item {
            id: carPlayOnlyLayer
            objectName: "carPlayOnlyLayer"
            anchors.fill: parent
            visible: app.carPlayOnly

            CarPlayView {
                objectName: "carPlayOnlyView"
                width: parent.width
                height: parent.height - strip.height
            }
            WarningStrip {
                id: strip
                objectName: "warningStrip"
                anchors.bottom: parent.bottom
                width: parent.width
            }
        }

        MenuOverlay {
            objectName: "menuOverlay"
            anchors.fill: parent
            visible: menu.open
        }
    }
}
