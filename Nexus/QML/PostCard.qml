import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

Rectangle {
    id: card
    property var hostPage
    width: ListView.view.width
    height: body.implicitHeight + 32
    radius: 12
    color: "white"
    border.color: "#e2e8eb"

    ColumnLayout {
        id: body
        anchors.fill: parent
        anchors.margins: 16
        spacing: 11

        RowLayout {
            Layout.fillWidth: true
            Rectangle {
                width: 38; height: 38; radius: 19
                color: "#e0efed"
                Text { anchors.centerIn: parent; text: model.authorUsername.charAt(0).toUpperCase(); color: "#2f766e"; font.bold: true }
            }
            ColumnLayout {
                spacing: 1
                RowLayout {
                    spacing: 7
                    Text { text: model.authorUsername; color: "#243432"; font.bold: true; font.pixelSize: 14 }
                    Rectangle {
                        visible: model.friendPost
                        width: friendLabel.implicitWidth + 12
                        height: 20
                        radius: 10
                        color: "#edf6d0"
                        Text {
                            id: friendLabel
                            anchors.centerIn: parent
                            text: "Friend"
                            color: "#52651b"
                            font.pixelSize: 10
                            font.bold: true
                        }
                    }
                }
                Text { text: model.timestamp; color: "#84918f"; font.pixelSize: 11 }
            }
            Item { Layout.fillWidth: true }
            Button {
                visible: model.canDelete
                text: "Delete"
                flat: true
                contentItem: Text { text: parent.text; color: "#a44545"; font.pixelSize: 12 }
                onClicked: { if (nexusBridge.deletePost(model.id)) hostPage.loadFeed() }
            }
        }

        Text {
            Layout.fillWidth: true
            text: model.content
            wrapMode: Text.Wrap
            color: "#273331"
            font.pixelSize: 15
            lineHeight: 1.25
        }

        Rectangle { Layout.fillWidth: true; height: 1; color: "#edf1f2" }

        RowLayout {
            Layout.fillWidth: true
            spacing: 6
            Button {
                text: (model.liked ? "Liked" : "Like") + "  " + model.likes
                flat: true
                contentItem: Text { text: parent.text; color: model.liked ? "#2f766e" : "#667572"; font.bold: model.liked }
                onClicked: { nexusBridge.handleLike(model.id); hostPage.loadFeed() }
            }
            Button {
                text: "Comments  " + model.commentCount
                flat: true
                contentItem: Text { text: parent.text; color: "#667572" }
                onClicked: {
                    nexusBridge.markPostViewed(model.id)
                    hostPage.navigationStack.push("Comments.qml", {
                        postID: model.id,
                        postContent: model.content,
                        postAuthor: model.authorUsername
                    })
                }
            }
            Item { Layout.fillWidth: true }
            Text { text: "#" + model.id; color: "#b3bfbd"; font.pixelSize: 11 }
        }
    }
}
