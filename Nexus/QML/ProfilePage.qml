import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

Page {
    id: page
    property var navigationStack: StackView.view
    background: Rectangle { color: "#f5f7fa" }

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
                Text { text: "Profile"; color: "#233330"; font.pixelSize: 20; font.bold: true }
                Item { Layout.fillWidth: true }
            }
        }

        Rectangle {
            Layout.preferredWidth: 500
            Layout.preferredHeight: 500
            Layout.alignment: Qt.AlignHCenter | Qt.AlignVCenter
            radius: 14
            color: "white"
            border.color: "#e2e8eb"

            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 28
                spacing: 14

                Rectangle {
                    Layout.alignment: Qt.AlignHCenter
                    width: 72; height: 72; radius: 36; color: "#e0efed"
                    Text { anchors.centerIn: parent; text: nexusBridge.currentUsername.charAt(0).toUpperCase(); color: "#2f766e"; font.pixelSize: 28; font.bold: true }
                }
                Text { Layout.alignment: Qt.AlignHCenter; text: nexusBridge.currentUsername; color: "#233330"; font.pixelSize: 22; font.bold: true }
                Text { Layout.alignment: Qt.AlignHCenter; text: "Account settings"; color: "#7b8987"; font.pixelSize: 13 }
                Rectangle { Layout.fillWidth: true; height: 1; color: "#edf1f2" }

                Text { text: "Change password"; color: "#435351"; font.pixelSize: 13; font.bold: true }
                TextField {
                    id: passwordInput
                    Layout.fillWidth: true
                    placeholderText: "Enter a new password"
                    color: "#243432"
                    placeholderTextColor: "#8a9896"
                    echoMode: TextInput.Password
                    padding: 12
                    background: Rectangle { radius: 8; color: "#f8fafb"; border.color: parent.activeFocus ? "#7aa8a2" : "#e2e8eb" }
                }
                Text { id: message; Layout.fillWidth: true; color: "#2f766e"; wrapMode: Text.Wrap; font.pixelSize: 13 }
                Button {
                    Layout.fillWidth: true
                    text: "Update password"
                    contentItem: Text { text: parent.text; color: "white"; horizontalAlignment: Text.AlignHCenter; font.bold: true }
                    background: Rectangle { radius: 7; color: "#2f766e" }
                    onClicked: {
                        if (passwordInput.text.length < 3) {
                            message.color = "#a44545"
                            message.text = "Use at least 3 characters."
                        } else if (nexusBridge.changePassword(passwordInput.text)) {
                            passwordInput.text = ""
                            message.color = "#2f766e"
                            message.text = "Password updated."
                        }
                    }
                }
                Item { Layout.fillHeight: true }
                Rectangle { Layout.fillWidth: true; height: 1; color: "#edf1f2" }
                Text { text: "Danger zone"; color: "#a44545"; font.pixelSize: 13; font.bold: true }
                Text { Layout.fillWidth: true; text: "Deleting your account removes your profile, posts, likes, and friend references."; color: "#7b8987"; wrapMode: Text.Wrap; font.pixelSize: 12 }
                Button {
                    Layout.fillWidth: true
                    text: confirmDelete ? "Confirm account deletion" : "Delete account"
                    property bool confirmDelete: false
                    contentItem: Text { text: parent.text; color: "#a44545"; horizontalAlignment: Text.AlignHCenter; font.bold: true }
                    background: Rectangle { radius: 7; color: "#fff7f7"; border.color: "#efdada" }
                    onClicked: {
                        if (!confirmDelete) { confirmDelete = true; return }
                        if (nexusBridge.deleteAccount()) {
                            navigationStack.clear()
                            navigationStack.push("LoginPage.qml")
                        }
                    }
                }
            }
        }
    }
}
