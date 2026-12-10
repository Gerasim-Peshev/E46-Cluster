import QtQuick

// Warning lamps; each shows only while active. group: "left", "right" or "all".
Row {
    property string group: "all"
    readonly property bool showLeft: group !== "right"
    readonly property bool showRight: group !== "left"
    spacing: 12

    component Lamp: Rectangle {
        property alias label: lampText.text
        property color tint: "#ff3b30"
        height: 44
        width: lampText.implicitWidth + 24
        radius: 8
        color: "transparent"
        border.color: tint
        border.width: 2
        Text {
            id: lampText
            anchors.centerIn: parent
            color: parent.tint
            font.pixelSize: 22
            font.bold: true
        }
    }

    Lamp { visible: showLeft && vehicle.turnLeft; label: "◀"; tint: "#34c759" }
    Lamp { visible: showLeft && vehicle.lampOil; label: "OIL" }
    Lamp { visible: showLeft && vehicle.lampCharge; label: "BAT" }
    Lamp { visible: showLeft && vehicle.lampBrake; label: "(!)" }
    Lamp { visible: showRight && vehicle.lampCheckEngine; label: "ENG"; tint: "#ff9f0a" }
    Lamp { visible: showRight && vehicle.highBeam; label: "≡D"; tint: "#0a84ff" }
    Lamp { visible: showRight && vehicle.turnRight; label: "▶"; tint: "#34c759" }
}
