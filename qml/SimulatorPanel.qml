import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// Desktop-only window that feeds fake car data into the cluster.
ApplicationWindow {
    width: 440
    height: 760
    visible: true
    title: "Simulator"

    component ValueSlider: ColumnLayout {
        property string label
        property string prop
        property real from
        property real to
        Layout.fillWidth: true
        Label { text: label + ": " + Math.round(vehicle[prop]) }
        Slider {
            Layout.fillWidth: true
            from: parent.from
            to: parent.to
            value: vehicle[parent.prop]
            onMoved: sim.set(parent.prop, value)
        }
    }
    component Flag: CheckBox {
        property string prop
        checked: vehicle[prop]
        onToggled: sim.set(prop, checked)
    }

    ScrollView {
        anchors.fill: parent
        ColumnLayout {
            width: 400
            x: 20
            spacing: 6
            Switch {
                text: "Demo drive"
                checked: sim.demo
                onToggled: sim.demo = checked
            }
            ValueSlider { label: "Speed (km/h)"; prop: "speedKmh"; from: 0; to: 260 }
            ValueSlider { label: "RPM"; prop: "rpm"; from: 0; to: 7000 }
            ValueSlider { label: "Coolant (°C)"; prop: "coolantC"; from: 40; to: 130 }
            ValueSlider { label: "Fuel (%)"; prop: "fuelPercent"; from: 0; to: 100 }
            ValueSlider { label: "Outside (°C)"; prop: "outsideTempC"; from: -20; to: 45 }
            ValueSlider { label: "Consumption (l/100 km)"; prop: "consumptionL100"; from: 0; to: 30 }
            Label { text: "Gear: " + (vehicle.gear > 0 ? vehicle.gear : "–") }
            GridLayout {
                columns: 2
                Flag { text: "Oil pressure"; prop: "lampOil" }
                Flag { text: "Charging"; prop: "lampCharge" }
                Flag { text: "Brake"; prop: "lampBrake" }
                Flag { text: "Check engine"; prop: "lampCheckEngine" }
                Flag { text: "Turn left"; prop: "turnLeft" }
                Flag { text: "Turn right"; prop: "turnRight" }
                Flag { text: "High beam"; prop: "highBeam" }
                Flag { text: "Headlights (night)"; prop: "headlightsOn" }
            }
            Label {
                Layout.fillWidth: true
                wrapMode: Text.WordWrap
                text: "R = R/T, V = Voice (hold 0.6 s = long press)"
                color: "gray"
            }
        }
    }
}
