import QtQuick
import QtQuick.Controls

ApplicationWindow {
    visible: true
    width: 480
    height: 320
    title: "Hola mundo"
    Label {
        anchors.centerIn: parent
        text: saludo
        font.pixelSize: 32
    }
}
