// QmlBridge.h
#ifndef QMLBRIDGE_H
#define QMLBRIDGE_H

#include <QObject>
#include <QQmlEngine>
#include <QVariant>
#include <QVariantList>
#include <QDebug> // For debugging messages

// Include all BLL Manager interfaces
#include "BusinessLogic/UserManager.h"
#include "BusinessLogic/FeedManager.h"
#include "BusinessLogic/HistoryManager.h"
#include "BusinessLogic/LikeManager.h" // Needed for LikeManager cleanup methods

class QmlBridge : public QObject {
    Q_OBJECT // CRITICAL: This macro enables Qt's Meta-Object System (MOC)

private:
    // Core Session State (Stored here in the Presentation Layer)
    int m_currentUserID;
    string currentUserName;

    // BLL Manager Pointers (Dependencies)
    UserManager* m_userManager;
    FeedManager* m_feedManager;
    HistoryManager* m_historyManager;

    // Helper to package Post data for QML (defined in .cpp)
    QVariantList packagePostsForQml(const std::vector<Post>& posts);
    QVariantList packageUsersForQml(const std::vector<User>& users);

public:
    // Constructor (Receives all necessary BLL pointers)
    QmlBridge(UserManager* um, FeedManager* fm, HistoryManager* hm, QObject *parent = nullptr);

    // --- CORE SESSION METHODS (Q_INVOKABLE) ---
    // Calls BLL login; stores the returned UserID in m_currentUserID.
    Q_INVOKABLE bool login(const QString& username, const QString& password);
    Q_INVOKABLE void logout();
    Q_INVOKABLE bool registerUser(const QString& username, const QString& password);
    Q_INVOKABLE bool itWorks();

    Q_INVOKABLE QVariantList getComments(int postID); // <--- NEW
    Q_INVOKABLE bool addComment(int postID, const QString& content);
    Q_INVOKABLE bool deleteComment(int postID, int commentID);

    // --- POST & FEED ACTIONS (Q_INVOKABLE) ---
    // Creates a new post using the session ID.
    Q_INVOKABLE bool createPost(const QString& content);

    // Returns the entire feed data, packaged as a QVariantList.
    Q_INVOKABLE QVariantList getDisplayFeed();

    // Searches the feed and returns a QVariantList of results.
    Q_INVOKABLE QVariantList searchFeed(const QString& keyword);

    // Sorts the feed and returns a QVariantList of results.
    Q_INVOKABLE QVariantList sortFeed(const QString& criteria, bool ascending);

    // Handles the like/unlike logic by passing the session ID.
    Q_INVOKABLE void handleLike(int postID);
    Q_INVOKABLE bool markPostViewed(int postID);

    // Handles soft deletion, passing session ID for authorization check.
    Q_INVOKABLE bool deletePost(int postID);

    Q_INVOKABLE bool changePassword(const QString& newPassword);

    // --- FRIEND ACTIONS (Q_INVOKABLE) ---
    Q_INVOKABLE bool addFriend(int friendUserID);
    Q_INVOKABLE bool removeFriend(int friendUserID);
    Q_INVOKABLE QVariantList searchFriends(const QString& keyword);
    Q_INVOKABLE QVariantList getUsers(const QString& keyword);
    Q_INVOKABLE bool deleteAccount();

    // --- HISTORY / UNDO ---
    Q_INVOKABLE bool undoLastAction();
    Q_INVOKABLE bool canUndo() const; // Checks if the stack is empty

    // --- UTILITY (Q_PROPERTY) ---
    // Q_PROPERTY allows QML to read this state variable (e.g., to check login status).
    Q_PROPERTY(int currentUserID READ currentUserID NOTIFY sessionChanged)
    int currentUserID() const { return m_currentUserID; }

    Q_PROPERTY(QString currentUsername READ currentUsername NOTIFY sessionChanged)
    QString currentUsername() const; // Defined in .cpp

signals:
    void sessionChanged();
};

#endif // QMLBRIDGE_H
