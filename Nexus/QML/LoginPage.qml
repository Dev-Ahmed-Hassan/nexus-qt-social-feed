import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

Page {
    id: page
    property var navigationStack: StackView.view
    property bool messageIsSuccess: false
    background: Rectangle { color: "#f4f7f9" }

    RowLayout {
        anchors.fill: parent
        spacing: 0

        Rectangle {
            Layout.fillHeight: true
            Layout.preferredWidth: Math.max(350, Math.min(620, page.width * 0.43))
            color: "#173f3a"

            Column {
                anchors.left: parent.left
                anchors.leftMargin: 64
                anchors.verticalCenter: parent.verticalCenter
                width: parent.width - 112
                spacing: 18

                NexusMark { width: 52; height: 52 }
                Text { text: "Nexus"; color: "white"; font.pixelSize: 40; font.bold: true }
                Text {
                    width: parent.width
                    text: "A small social workspace built around core data structures."
                    color: "#c6d8d5"
                    font.pixelSize: 18
                    wrapMode: Text.Wrap
                    lineHeight: 1.25
                }
                Rectangle { width: 54; height: 3; radius: 2; color: "#d7f26b" }
                Text {
                    width: parent.width
                    text: "Queues for the feed. Linked lists for relationships. A stack for undo."
                    color: "#9eb9b5"
                    font.pixelSize: 14
                    wrapMode: Text.Wrap
                    lineHeight: 1.35
                }
            }
        }

        Item {
            Layout.fillWidth: true
            Layout.fillHeight: true

            Rectangle {
                width: Math.min(460, parent.width - 64)
                height: 500
                anchors.centerIn: parent
                radius: 18
                color: "white"
                border.color: "#e2e8ec"

                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 34
                    spacing: 14

                    Text { text: "Welcome back"; color: "#172321"; font.pixelSize: 27; font.bold: true }
                    Text { text: "Sign in or create an account to continue."; color: "#6c7b79"; font.pixelSize: 14 }
                    Item { height: 8 }

                    Text { text: "Username"; color: "#435351"; font.pixelSize: 13; font.bold: true }
                    TextField {
                        id: usernameInput
                        Layout.fillWidth: true
                        placeholderText: "Your username"
                        color: "#243432"
                        placeholderTextColor: "#8a9896"
                        padding: 13
                        selectByMouse: true
                        background: Rectangle { radius: 8; color: "#f8fafb"; border.color: parent.activeFocus ? "#2f766e" : "#dce4e7" }
                        onAccepted: passwordInput.forceActiveFocus()
                    }

                    Text { text: "Password"; color: "#435351"; font.pixelSize: 13; font.bold: true }
                    TextField {
                        id: passwordInput
                        Layout.fillWidth: true
                        placeholderText: "Your password"
                        color: "#243432"
                        placeholderTextColor: "#8a9896"
                        echoMode: TextInput.Password
                        padding: 13
                        selectByMouse: true
                        background: Rectangle { radius: 8; color: "#f8fafb"; border.color: parent.activeFocus ? "#2f766e" : "#dce4e7" }
                        onAccepted: signIn()
                    }

                    Text {
                        id: message
                        Layout.fillWidth: true
                        visible: text.length > 0
                        color: page.messageIsSuccess ? "#2f766e" : "#b44848"
                        font.pixelSize: 13
                        wrapMode: Text.Wrap
                    }

                    Item { Layout.fillHeight: true }

                    Button {
                        Layout.fillWidth: true
                        text: "Sign in"
                        padding: 13
                        contentItem: Text { text: parent.text; color: "white"; font.bold: true; horizontalAlignment: Text.AlignHCenter }
                        background: Rectangle { radius: 8; color: parent.down ? "#245f59" : "#2f766e" }
                        onClicked: signIn()
                    }
                    Button {
                        Layout.fillWidth: true
                        text: "Create account"
                        padding: 13
                        contentItem: Text { text: parent.text; color: "#2f766e"; font.bold: true; horizontalAlignment: Text.AlignHCenter }
                        background: Rectangle { radius: 8; color: parent.down ? "#e7f1ef" : "#f4f9f8"; border.color: "#cfe0dd" }
                        onClicked: register()
                    }
                }
            }
        }
    }

    function validate() {
        if (usernameInput.text.trim().length < 2 || passwordInput.text.length < 3) {
            message.text = "Use at least 2 characters for the username and 3 for the password."
            return false
        }
        return true
    }

    function openFeed() {
        usernameInput.text = ""
        passwordInput.text = ""
        navigationStack.push("FeedPage.qml")
    }

    function signIn() {
        messageIsSuccess = false
        message.text = ""
        if (!validate()) return
        if (nexusBridge.login(usernameInput.text.trim(), passwordInput.text)) openFeed()
        else message.text = "That username and password combination was not found."
    }

    function register() {
        messageIsSuccess = false
        message.text = ""
        if (!validate()) return
        var username = usernameInput.text.trim()
        var password = passwordInput.text
        if (!nexusBridge.registerUser(username, password)) {
            message.text = "That username is already in use."
            return
        }
        passwordInput.text = ""
        messageIsSuccess = true
        message.text = "Account created successfully. Sign in to continue."
        passwordInput.forceActiveFocus()
    }
}
