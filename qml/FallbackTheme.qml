import QtQuick

// Last-resort theme when no theme on disk can be loaded.
Item {
    objectName: "fallbackTheme"

    Row {
        anchors.centerIn: parent
        anchors.verticalCenterOffset: -40
        spacing: 160
        Text {
            text: Math.round(units.speed(vehicle.speedKmh)) + " " + units.speedLabel
            color: "white"
            font.pixelSize: 96
        }
        Text {
            text: vehicle.rpm + " rpm"
            color: "white"
            font.pixelSize: 96
        }
    }
    WarningStrip {
        anchors.bottom: parent.bottom
        width: parent.width
    }
}
