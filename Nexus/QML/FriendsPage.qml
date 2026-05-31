import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

Page {
    id: page
    property var navigationStack: StackView.view
    background: Rectangle { color: "#f5f7fa" }
    ListModel { id: peopleModel }

    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        Rectangle {
            Layout.fillWidth: true
            Layout.preferredHeight: 68
            color: "white"
            border.color: "#e5ebee"
            RowLayout {
                anchors.fill: parent
                anchors.leftMargin: 24
                anchors.rightMargin: 24
                Button {
                    text: "Back"
                    flat: true
                    contentItem: Text { text: parent.text; color: "#2f766e"; font.bold: true }
                    onClicked: navigationStack.pop()
                }
                Text { text: "People"; color: "#233330"; font.pixelSize: 20; font.bold: true }
                Item { Layout.fillWidth: true }
                TextField {
                    id: searchInput
                    Layout.preferredWidth: 300
                    placeholderText: "Search by username"
                    color: "#243432"
                    placeholderTextColor: "#8a9896"
                    background: Rectangle { radius: 8; color: "#f8fafb"; border.color: parent.activeFocus ? "#7aa8a2" : "#e2e8eb" }
                    onTextChanged: loadPeople()
                }
            }
        }

        ColumnLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.leftMargin: Math.max(24, (page.width - 760) / 2)
            Layout.rightMargin: Math.max(24, (page.width - 760) / 2)
            Layout.topMargin: 24
            Layout.bottomMargin: 24
            spacing: 12

            Text { text: "Build your network"; color: "#233330"; font.pixelSize: 22; font.bold: true }
            Text { text: "Friend relationships are stored in your custom doubly linked list."; color: "#71817f"; font.pixelSize: 14 }

            ListView {
                Layout.fillWidth: true
                Layout.fillHeight: true
                spacing: 10
                clip: true
                model: peopleModel
                delegate: Rectangle {
                    width: ListView.view.width
                    height: 72
                    radius: 10
                    color: "white"
                    border.color: "#e2e8eb"
                    RowLayout {
                        anchors.fill: parent
                        anchors.margins: 14
                        Rectangle {
                            width: 38; height: 38; radius: 19; color: "#e0efed"
                            Text { anchors.centerIn: parent; text: model.username.charAt(0).toUpperCase(); color: "#2f766e"; font.bold: true }
                        }
                        ColumnLayout {
                            Layout.fillWidth: true
                            Text { text: model.username; color: "#2b3937"; font.bold: true }
                            Text { text: model.isFriend ? "In your network" : "Suggested connection"; color: "#84918f"; font.pixelSize: 12 }
                        }
                        Button {
                            text: model.isFriend ? "Remove" : "Add friend"
                            contentItem: Text { text: parent.text; color: model.isFriend ? "#a44545" : "#2f766e"; font.bold: true }
                            background: Rectangle { radius: 7; color: model.isFriend ? "#fff7f7" : "#f0f8f6"; border.color: model.isFriend ? "#efdada" : "#d0e3e0" }
                            onClicked: {
                                if (model.isFriend) nexusBridge.removeFriend(model.id)
                                else nexusBridge.addFriend(model.id)
                                loadPeople()
                            }
                        }
                    }
                }
                Text { anchors.centerIn: parent; visible: peopleModel.count === 0; text: "No users found."; color: "#7b8987" }
            }
        }
    }

    function loadPeople() {
        peopleModel.clear()
        var users = nexusBridge.getUsers(searchInput.text.trim())
        for (var i = 0; users && i < users.length; ++i) peopleModel.append(users[i])
    }
    Component.onCompleted: loadPeople()
}
