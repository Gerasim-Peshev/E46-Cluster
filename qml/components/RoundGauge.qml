import QtQuick

// Needle gauge with a 270° sweep. needleValue is value clamped to [min, max].
Item {
    id: gauge
    property real value: 0
    property real min: 0
    property real max: 100
    property real redFrom: max + 1
    property real majorStep: 20
    property real labelDivisor: 1
    property string label: ""
    property string unit: ""
    property string readout: Math.round(value).toString()
    property bool night: false
    readonly property real needleValue: Math.max(min, Math.min(max, value))
    readonly property real startAngle: -225 // degrees, canvas convention (0 = 3 o'clock)
    readonly property real sweep: 270
    readonly property color ink: night ? "#9a9a9a" : "white"

    width: 400
    height: 400

    function angleFor(v) { return startAngle + (v - min) / (max - min) * sweep }

    Canvas {
        id: dial
        anchors.fill: parent
        onPaint: {
            const ctx = getContext("2d")
            const r = Math.min(width, height) / 2
            const cx = width / 2, cy = height / 2
            ctx.reset()
            const steps = Math.round((gauge.max - gauge.min) / gauge.majorStep)
            for (let i = 0; i <= steps * 2; ++i) {
                const v = gauge.min + i * gauge.majorStep / 2
                const a = gauge.angleFor(v) * Math.PI / 180
                const major = i % 2 === 0
                const inner = r * (major ? 0.80 : 0.86)
                ctx.strokeStyle = v >= gauge.redFrom ? "#ff3b30" : gauge.ink
                ctx.lineWidth = major ? r * 0.025 : r * 0.012
                ctx.beginPath()
                ctx.moveTo(cx + Math.cos(a) * inner, cy + Math.sin(a) * inner)
                ctx.lineTo(cx + Math.cos(a) * r * 0.93, cy + Math.sin(a) * r * 0.93)
                ctx.stroke()
                if (major) {
                    ctx.fillStyle = v >= gauge.redFrom ? "#ff3b30" : gauge.ink
                    ctx.font = Math.round(r * 0.11) + "px sans-serif"
                    ctx.textAlign = "center"
                    ctx.textBaseline = "middle"
                    ctx.fillText(Math.round(v / gauge.labelDivisor), cx + Math.cos(a) * r * 0.66, cy + Math.sin(a) * r * 0.66)
                }
            }
            if (gauge.redFrom <= gauge.max) {
                ctx.strokeStyle = "#ff3b30"
                ctx.lineWidth = r * 0.04
                ctx.beginPath()
                ctx.arc(cx, cy, r * 0.95, gauge.angleFor(gauge.redFrom) * Math.PI / 180, gauge.angleFor(gauge.max) * Math.PI / 180)
                ctx.stroke()
            }
        }
        Component.onCompleted: requestPaint()
    }
    onNightChanged: dial.requestPaint()
    onMaxChanged: dial.requestPaint()
    onWidthChanged: dial.requestPaint()

    Rectangle {
        id: needle
        width: Math.max(4, gauge.width * 0.014)
        height: gauge.height * 0.42
        radius: width / 2
        color: "#ff6a00"
        antialiasing: true
        x: gauge.width / 2 - width / 2
        y: gauge.height / 2 - height
        transformOrigin: Item.Bottom
        rotation: gauge.angleFor(gauge.needleValue) + 90
        Behavior on rotation { NumberAnimation { duration: 90 } }
    }
    Rectangle {
        anchors.centerIn: parent
        width: gauge.width * 0.08
        height: width
        radius: width / 2
        color: "#222222"
        border.color: "#ff6a00"
        border.width: 2
    }
    Column {
        anchors.horizontalCenter: parent.horizontalCenter
        y: gauge.height * 0.64
        Text {
            anchors.horizontalCenter: parent.horizontalCenter
            text: gauge.readout
            color: gauge.ink
            font.pixelSize: gauge.height * 0.10
            font.bold: true
        }
        Text {
            anchors.horizontalCenter: parent.horizontalCenter
            text: gauge.unit
            color: "#8e8e93"
            font.pixelSize: gauge.height * 0.05
        }
    }
}
