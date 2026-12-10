import QtQuick
import Cluster

// Theme 3: speedometer left, CarPlay map in the middle, rev counter right.
Item {
    width: 1920
    height: 720

    RoundGauge {
        objectName: "speedGauge"
        x: 20; y: 30; width: 440; height: 440
        value: units.speed(vehicle.speedKmh)
        max: units.speedLabel === "mph" ? 160 : 260
        majorStep: 20
        unit: units.speedLabel
        night: app.night
    }
    Column {
        x: 20; y: 500
        width: 440
        spacing: 16
        GearIndicator { anchors.horizontalCenter: parent.horizontalCenter }
        Lamps { group: "left"; anchors.horizontalCenter: parent.horizontalCenter }
    }

    CarPlayView {
        objectName: "carPlayView"
        x: 480
        width: 960
        height: 720
    }

    RoundGauge {
        objectName: "rpmGauge"
        x: 1460; y: 30; width: 440; height: 440
        value: vehicle.rpm
        max: 7000; redFrom: 6000; majorStep: 1000; labelDivisor: 1000
        readout: vehicle.rpm
        unit: "rpm"
        night: app.night
    }
    Column {
        x: 1460; y: 500
        width: 440
        spacing: 16
        Text {
            anchors.horizontalCenter: parent.horizontalCenter
            text: Math.round(units.temp(vehicle.coolantC)) + " " + units.tempLabel + "   " + Math.round(vehicle.fuelPercent) + " %"
            color: "white"
            font.pixelSize: 30
        }
        Lamps { group: "right"; anchors.horizontalCenter: parent.horizontalCenter }
    }
}
