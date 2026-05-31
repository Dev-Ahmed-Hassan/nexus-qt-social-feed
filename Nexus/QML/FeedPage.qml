import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

Page {
    id: feedPage
    property var navigationStack: StackView.view
    background: Rectangle { color: "#f5f7fa" }

    ListModel { id: feedModel }

    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        Rectangle {
            Layout.fillWidth: true
            Layout.preferredHeight: 68
            color: "#ffffff"
            border.color: "#e5ebee"

            RowLayout {
                anchors.fill: parent
                anchors.leftMargin: 28
                anchors.rightMargin: 28
                spacing: 18

                NexusMark { width: 34; height: 34 }
                Text { text: "Nexus"; color: "#173f3a"; font.pixelSize: 22; font.bold: true }

                TextField {
                    id: searchInput
                    Layout.fillWidth: true
                    Layout.maximumWidth: 420
                    placeholderText: "Search posts"
                    color: "#243432"
                    placeholderTextColor: "#8a9896"
                    leftPadding: 14
                    rightPadding: 14
                    background: Rectangle { radius: 8; color: "#f5f7f8"; border.color: parent.activeFocus ? "#7aa8a2" : "#e2e8eb" }
                    onAccepted: search()
                    onTextChanged: search()
                }

                Item { Layout.fillWidth: true }

                Button {
                    text: "People"
                    flat: true
                    contentItem: Text { text: parent.text; color: "#2f766e"; font.bold: true }
                    onClicked: navigationStack.push("FriendsPage.qml")
                }
                Button {
                    text: nexusBridge.currentUsername
                    flat: true
                    contentItem: Text { text: parent.text; color: "#435351"; font.bold: true }
                    onClicked: navigationStack.push("ProfilePage.qml")
                }
                Button {
                    text: "Sign out"
                    flat: true
                    contentItem: Text { text: parent.text; color: "#a44545"; font.bold: true }
                    onClicked: { nexusBridge.logout(); navigationStack.pop() }
                }
            }
        }

        RowLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.leftMargin: 28
            Layout.rightMargin: 28
            Layout.topMargin: 24
            Layout.bottomMargin: 24
            spacing: 22

            ColumnLayout {
                Layout.fillWidth: true
                Layout.fillHeight: true
                Layout.maximumWidth: Math.min(920, feedPage.width - 360)
                spacing: 16

                Rectangle {
                    Layout.fillWidth: true
                    Layout.preferredHeight: 172
                    color: "white"
                    radius: 12
                    border.color: "#e2e8eb"

                    ColumnLayout {
                        anchors.fill: parent
                        anchors.margins: 18
                        spacing: 10
                        Text { text: "Share an update"; color: "#233330"; font.pixelSize: 16; font.bold: true }
                        TextArea {
                            id: postInput
                            Layout.fillWidth: true
                            Layout.fillHeight: true
                            placeholderText: "What are you working on?"
                            color: "#243432"
                            placeholderTextColor: "#8a9896"
                            wrapMode: TextEdit.Wrap
                            background: Rectangle { radius: 8; color: "#f8fafb"; border.color: "#e2e8eb" }
                        }
                        Button {
                            Layout.alignment: Qt.AlignRight
                            text: "Publish"
                            contentItem: Text { text: parent.text; color: "white"; font.bold: true }
                            background: Rectangle { radius: 7; color: parent.down ? "#245f59" : "#2f766e" }
                            onClicked: createPost()
                        }
                    }
                }

                RowLayout {
                    Layout.fillWidth: true
                    Text { text: "Your feed"; color: "#233330"; font.pixelSize: 18; font.bold: true }
                    Item { Layout.fillWidth: true }
                    ComboBox {
                        id: sortBox
                        textRole: "text"
                        contentItem: Text {
                            leftPadding: 10
                            rightPadding: sortBox.indicator.width + 10
                            text: sortBox.displayText
                            color: "#435351"
                            verticalAlignment: Text.AlignVCenter
                        }
                        model: ListModel {
                            ListElement { text: "Newest first"; criteria: "timestamp"; ascending: false }
                            ListElement { text: "Oldest first"; criteria: "timestamp"; ascending: true }
                            ListElement { text: "Most liked"; criteria: "likes"; ascending: false }
                            ListElement { text: "Least liked"; criteria: "likes"; ascending: true }
                        }
                        onActivated: function(index) {
                            var item = model.get(index)
                            updateFeed(nexusBridge.sortFeed(item.criteria, item.ascending))
                        }
                    }
                    Button {
                        text: "Undo"
                        enabled: nexusBridge.canUndo()
                        onClicked: { if (nexusBridge.undoLastAction()) loadFeed() }
                    }
                }

                ListView {
                    id: feedList
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    spacing: 12
                    clip: true
                    model: feedModel
                    delegate: PostCard { hostPage: feedPage }

                    Text {
                        anchors.centerIn: parent
                        visible: feedModel.count === 0
                        text: searchInput.text.length > 0 ? "No posts matched your search." : "No posts yet. Start the conversation."
                        color: "#71817f"
                        font.pixelSize: 15
                    }
                }
            }

            Rectangle {
                Layout.preferredWidth: Math.min(320, Math.max(270, feedPage.width * 0.22))
                Layout.fillHeight: true
                radius: 12
                color: "#173f3a"

                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 22
                    spacing: 14
                    Text { text: "Hello, " + nexusBridge.currentUsername; color: "white"; font.pixelSize: 22; font.bold: true; wrapMode: Text.Wrap; Layout.fillWidth: true }
                    Text { text: "Nexus shows new posts first and gives updates from your friends a boost. Posts you already opened remain available lower in the feed."; color: "#bdd2cf"; font.pixelSize: 14; wrapMode: Text.Wrap; Layout.fillWidth: true; lineHeight: 1.25 }
                    Rectangle { Layout.fillWidth: true; height: 1; color: "#36645f" }
                    Text { text: "Project structures"; color: "#d7f26b"; font.pixelSize: 13; font.bold: true }
                    Text { text: "Circular queue  -  feed\nLinked list  -  comments and friends\nSet list  -  likes and viewed posts\nStack  -  undo history"; color: "#dce9e7"; font.pixelSize: 13; lineHeight: 1.45 }
                    Item { Layout.fillHeight: true }
                    Button {
                        Layout.fillWidth: true
                        text: "Find people"
                        contentItem: Text { text: parent.text; color: "#173f3a"; font.bold: true; horizontalAlignment: Text.AlignHCenter }
                        background: Rectangle { radius: 7; color: "#d7f26b" }
                        onClicked: navigationStack.push("FriendsPage.qml")
                    }
                }
            }
        }
    }

    function updateFeed(items) {
        feedModel.clear()
        for (var i = 0; items && i < items.length; ++i) feedModel.append(items[i])
    }
    function loadFeed() { updateFeed(nexusBridge.getDisplayFeed()) }
    function search() {
        var keyword = searchInput.text.trim()
        if (keyword.length === 0) loadFeed()
        else updateFeed(nexusBridge.searchFeed(keyword))
    }
    function createPost() {
        var content = postInput.text.trim()
        if (content.length > 0 && nexusBridge.createPost(content)) {
            postInput.text = ""
            loadFeed()
        }
    }
    Component.onCompleted: loadFeed()
}
