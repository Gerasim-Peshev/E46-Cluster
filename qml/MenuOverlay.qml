import QtQuick

// The steering-wheel menu drawn over everything.
Rectangle {
    color: "#cc000000"

    Rectangle {
        anchors.centerIn: parent
        width: 720
        height: column.height + 64
        radius: 20
        color: "#1a1a1a"
        border.color: "#333333"

        Column {
            id: column
            anchors.centerIn: parent
            width: parent.width - 64
            spacing: 8

            Text {
                text: menu.title
                color: "#888888"
                font.pixelSize: 26
                bottomPadding: 12
            }
            Repeater {
                model: menu.items
                delegate: Rectangle {
                    required property var modelData
                    required property int index
                    readonly property bool focused: index === menu.focusIndex
                    width: column.width
                    height: 64
                    radius: 12
                    color: focused ? "#ff6a00" : "transparent"

                    Text {
                        anchors.left: parent.left
                        anchors.leftMargin: 20
                        anchors.verticalCenter: parent.verticalCenter
                        text: modelData.label
                        color: parent.focused ? "black" : "white"
                        font.pixelSize: 30
                    }
                    Text {
                        anchors.right: parent.right
                        anchors.rightMargin: 20
                        anchors.verticalCenter: parent.verticalCenter
                        text: modelData.value === "active" ? "●" : modelData.value
                        color: parent.focused ? "black" : "#aaaaaa"
                        font.pixelSize: 26
                    }
                }
            }
        }
    }
}
