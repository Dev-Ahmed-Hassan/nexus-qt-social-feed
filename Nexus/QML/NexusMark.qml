import QtQuick 2.15

Item {
    id: mark
    property color backgroundColor: "#d7f26b"
    property color lineColor: "#173f3a"
    implicitWidth: 46
    implicitHeight: 46

    Rectangle {
        anchors.fill: parent
        radius: width * 0.3
        color: mark.backgroundColor
    }

    Rectangle {
        width: parent.width * 0.13
        height: parent.height * 0.5
        radius: width / 2
        color: mark.lineColor
        anchors.left: parent.left
        anchors.leftMargin: parent.width * 0.27
        anchors.verticalCenter: parent.verticalCenter
    }

    Rectangle {
        width: parent.width * 0.13
        height: parent.height * 0.5
        radius: width / 2
        color: mark.lineColor
        anchors.right: parent.right
        anchors.rightMargin: parent.width * 0.27
        anchors.verticalCenter: parent.verticalCenter
    }

    Rectangle {
        width: parent.width * 0.13
        height: parent.height * 0.58
        radius: width / 2
        color: mark.lineColor
        anchors.centerIn: parent
        rotation: -38
    }
}
