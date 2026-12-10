import QtQuick
import Cluster

// Theme 1: data from the car only, no CarPlay.
Item {
    width: 1920
    height: 720

    RoundGauge {
        objectName: "speedGauge"
        x: 60; y: 24; width: 600; height: 600
        value: units.speed(vehicle.speedKmh)
        max: units.speedLabel === "mph" ? 160 : 260
        majorStep: 20
        unit: units.speedLabel
        night: app.night
    }

    Column {
        x: 720; y: 40
        width: 480
        spacing: 22
        GearIndicator { anchors.horizontalCenter: parent.horizontalCenter; font.pixelSize: 140 }
        BarGauge {
            label: "Coolant"
            value: vehicle.coolantC; min: 40; max: 130; warnFrom: 115
            valueText: Math.round(units.temp(vehicle.coolantC)) + " " + units.tempLabel
        }
        BarGauge {
            label: "Fuel"
            value: vehicle.fuelPercent; warnFrom: 10; warnBelow: true
            valueText: Math.round(vehicle.fuelPercent) + " %"
        }
        Row {
            spacing: 60
            anchors.horizontalCenter: parent.horizontalCenter
            Text { text: Math.round(units.temp(vehicle.outsideTempC)) + " " + units.tempLabel; color: "white"; font.pixelSize: 30 }
            Text { text: vehicle.consumptionL100.toFixed(1) + " l/100 km"; color: "white"; font.pixelSize: 30 }
        }
    }

    RoundGauge {
        objectName: "rpmGauge"
        x: 1260; y: 24; width: 600; height: 600
        value: vehicle.rpm
        max: 7000; redFrom: 6000; majorStep: 1000; labelDivisor: 1000
        readout: vehicle.rpm
        unit: "rpm"
        night: app.night
    }

    WarningStrip {
        anchors.bottom: parent.bottom
        width: parent.width
        showSpeed: false
    }
}
