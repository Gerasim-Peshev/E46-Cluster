import QtQuick

// Stage 1 placeholder: where the CarPlay picture will be drawn.
Rectangle {
    color: "#1c1c1e"
    radius: 16
    border.color: "#2c2c2e"

    Column {
        anchors.centerIn: parent
        spacing: 8
        Text {
            anchors.horizontalCenter: parent.horizontalCenter
            text: strings.revision, strings.t("carplay.placeholder")
            color: "#8e8e93"
            font.pixelSize: 40
        }
        Text {
            anchors.horizontalCenter: parent.horizontalCenter
            text: Math.round(parent.parent.width) + " × " + Math.round(parent.parent.height)
            color: "#636366"
            font.pixelSize: 22
        }
    }
}
