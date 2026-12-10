import QtQuick

// Horizontal bar with a label and value text; turns red past warnFrom.
Item {
    property string label: ""
    property string valueText: ""
    property real value: 0
    property real min: 0
    property real max: 100
    property real warnFrom: max + 1
    property bool warnBelow: false
    readonly property real fraction: Math.max(0, Math.min(1, (value - min) / (max - min)))
    readonly property bool warning: warnBelow ? value <= warnFrom : value >= warnFrom
    width: 480
    height: 56

    Text { text: parent.label; color: "#8e8e93"; font.pixelSize: 20 }
    Text { anchors.right: parent.right; text: parent.valueText; color: "white"; font.pixelSize: 20; font.bold: true }
    Rectangle {
        anchors.bottom: parent.bottom
        width: parent.width
        height: 12
        radius: 6
        color: "#2c2c2e"
        Rectangle {
            width: parent.width * parent.parent.fraction
            height: parent.height
            radius: 6
            color: parent.parent.warning ? "#ff3b30" : "#ff6a00"
        }
    }
}
