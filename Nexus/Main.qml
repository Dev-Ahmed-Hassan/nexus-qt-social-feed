import QtQuick 2.15
import QtQuick.Window 2.15
import QtQuick.Controls 2.15

Window {
    id: window
    visible: true
    width: 1120
    height: 760
    minimumWidth: 860
    minimumHeight: 620
    title: "Nexus"
    color: "#f5f7fa"

    StackView {
        id: appStack
        anchors.fill: parent
        initialItem: "QML/LoginPage.qml"
    }
}
