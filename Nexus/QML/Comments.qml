import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

Page {
    id: page
    property int postID: -1
    property string postContent: ""
    property string postAuthor: ""
    property var navigationStack: StackView.view
    background: Rectangle { color: "#f5f7fa" }

    ListModel { id: commentModel }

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
                Text { text: "Discussion"; color: "#233330"; font.pixelSize: 20; font.bold: true }
                Item { Layout.fillWidth: true }
                Text { text: commentModel.count + (commentModel.count === 1 ? " comment" : " comments"); color: "#758481" }
            }
        }

        ListView {
            id: list
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.leftMargin: Math.max(24, (page.width - 760) / 2)
            Layout.rightMargin: Math.max(24, (page.width - 760) / 2)
            Layout.topMargin: 20
            spacing: 10
            clip: true
            model: commentModel

            header: Rectangle {
                width: list.width
                height: originalBody.implicitHeight + 32
                radius: 12
                color: "#173f3a"
                ColumnLayout {
                    id: originalBody
                    anchors.fill: parent
                    anchors.margins: 16
                    spacing: 8
                    Text { text: "Original post by " + postAuthor; color: "#d7f26b"; font.pixelSize: 12; font.bold: true }
                    Text { Layout.fillWidth: true; text: postContent; color: "white"; font.pixelSize: 15; wrapMode: Text.Wrap; lineHeight: 1.25 }
                }
            }

            delegate: Rectangle {
                width: list.width
                height: row.implicitHeight + 28
                radius: 10
                color: "white"
                border.color: "#e2e8eb"
                RowLayout {
                    id: row
                    anchors.fill: parent
                    anchors.margins: 14
                    spacing: 12
                    Rectangle {
                        width: 34; height: 34; radius: 17; color: "#e0efed"
                        Text { anchors.centerIn: parent; text: model.authorUsername.charAt(0).toUpperCase(); color: "#2f766e"; font.bold: true }
                    }
                    ColumnLayout {
                        Layout.fillWidth: true
                        spacing: 3
                        RowLayout {
                            Layout.fillWidth: true
                            Text { text: model.authorUsername; color: "#2b3937"; font.bold: true; font.pixelSize: 13 }
                            Text { text: model.timestamp; color: "#9aa6a4"; font.pixelSize: 11 }
                        }
                        Text { Layout.fillWidth: true; text: model.content; color: "#43514f"; wrapMode: Text.Wrap; font.pixelSize: 14 }
                    }
                    Button {
                        visible: model.canDelete
                        text: "Delete"
                        flat: true
                        contentItem: Text { text: parent.text; color: "#a44545"; font.pixelSize: 12 }
                        onClicked: { if (nexusBridge.deleteComment(postID, model.id)) loadComments() }
                    }
                }
            }

            footer: Item { height: 14 }

            Text {
                anchors.centerIn: parent
                visible: commentModel.count === 0
                text: "No comments yet. Add the first response."
                color: "#7b8987"
            }
        }

        Rectangle {
            Layout.fillWidth: true
            Layout.preferredHeight: 76
            color: "white"
            border.color: "#e5ebee"
            RowLayout {
                anchors.fill: parent
                anchors.leftMargin: Math.max(24, (page.width - 760) / 2)
                anchors.rightMargin: Math.max(24, (page.width - 760) / 2)
                spacing: 10
                TextField {
                    id: input
                    Layout.fillWidth: true
                    placeholderText: "Write a thoughtful response"
                    color: "#243432"
                    placeholderTextColor: "#8a9896"
                    padding: 12
                    background: Rectangle { radius: 8; color: "#f8fafb"; border.color: parent.activeFocus ? "#7aa8a2" : "#e2e8eb" }
                    onAccepted: submit()
                }
                Button {
                    text: "Comment"
                    enabled: input.text.trim().length > 0
                    contentItem: Text { text: parent.text; color: "white"; font.bold: true }
                    background: Rectangle { radius: 7; color: parent.enabled ? "#2f766e" : "#aab8b6" }
                    onClicked: submit()
                }
            }
        }
    }

    function loadComments() {
        commentModel.clear()
        var items = nexusBridge.getComments(postID)
        for (var i = 0; items && i < items.length; ++i) commentModel.append(items[i])
    }
    function submit() {
        var content = input.text.trim()
        if (content.length > 0 && nexusBridge.addComment(postID, content)) {
            input.text = ""
            loadComments()
        }
    }
    Component.onCompleted: loadComments()
}
