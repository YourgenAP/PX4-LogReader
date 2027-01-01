import QtQuick
import QtQuick.Layouts
import QtGraphs

Rectangle {
    id: _plotField
    required property string title

    height: 250

    border.color: '#cccccc'

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 5

        Text {
            text: _plotField.title
        }

        GraphsView {
            Layout.fillWidth: true
            Layout.fillHeight: true

            axisX: ValueAxis {
                max: 100
            }

            axisY: ValueAxis {
                max: 360
            }

            LineSeries {
                id: _plotSeries

                XYPoint { x: 0; y: 50 }
                XYPoint { x: 50; y: 100 }
                XYPoint { x: 100; y: 150 }
            }
        }
    }
}
