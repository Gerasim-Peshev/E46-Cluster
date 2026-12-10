import QtQuick

// Current gear, "–" when it can't be worked out.
Text {
    text: vehicle.gear > 0 ? vehicle.gear : "–"
    color: "white"
    font.pixelSize: 72
    font.bold: true
}
