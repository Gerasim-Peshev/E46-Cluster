import QtQuick

// Permanent black strip: speed in the middle, lamps light only while active.
Rectangle {
    property bool showSpeed: true
    height: 64
    color: "black"

    Lamps {
        group: "left"
        anchors.left: parent.left
        anchors.leftMargin: 24
        anchors.verticalCenter: parent.verticalCenter
    }
    Text {
        objectName: "stripSpeed"
        visible: parent.showSpeed
        anchors.centerIn: parent
        text: Math.round(units.speed(vehicle.speedKmh)) + " " + units.speedLabel
        color: "white"
        font.pixelSize: 36
        font.bold: true
    }
    Lamps {
        group: "right"
        anchors.right: parent.right
        anchors.rightMargin: 24
        anchors.verticalCenter: parent.verticalCenter
    }
}
