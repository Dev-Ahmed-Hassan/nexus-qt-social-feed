// QmlBridge.cpp

#include "QmlBridge.h"
#include <QDebug>
#include <QVariantMap>
#include <stdexcept>

using namespace std;

// --- Constructor ---
QmlBridge::QmlBridge(UserManager* um, FeedManager* fm, HistoryManager* hm, QObject *parent)
    : QObject(parent),
    m_currentUserID(0),
    m_userManager(um),
    m_feedManager(fm),
    m_historyManager(hm),
    currentUserName("placeholder")
{
    qDebug() << "QmlBridge initialized and ready to communicate with BLL.";
}

// --- CORE SESSION METHODS ---

bool QmlBridge::login(const QString& username, const QString& password) {
    User* user = m_userManager->login(username.toStdString(), password.toStdString());

    if (user) {
        m_currentUserID = user->getUserID();
        currentUserName = user->getUsername();
        emit sessionChanged();
        qDebug() << "User logged in: ID" << m_currentUserID;
        return true;
    }
    m_currentUserID = 0;

    return false;
}

void QmlBridge::logout() {
    m_currentUserID = 0;
    emit sessionChanged();
    qDebug() << "User logged out. Session reset.";
}

bool QmlBridge::itWorks(){
    return true;
}


bool QmlBridge::registerUser(const QString& username, const QString& password) {
    // 1. Call BLL to register user (UserManager handles uniqueness check and persistence)
    return m_userManager->registerUser(username.toStdString(), password.toStdString());
}

// --- POST & FEED ACTIONS ---

bool QmlBridge::createPost(const QString& content) {
    if (m_currentUserID == 0) { qWarning() << "Error: User not logged in."; return false; }

    try {
        m_feedManager->createPost(content.toStdString(), m_currentUserID);
        return true;
    } catch (const runtime_error& e) {
        qCritical() << "Error creating post:" << e.what();
        return false;
    }
}

QVariantList QmlBridge::getDisplayFeed() {
    if (m_currentUserID == 0) { qWarning() << "Error: User not logged in."; return QVariantList(); }

    std::vector<Post> posts = m_feedManager->getDisplayFeed(m_currentUserID);
    return packagePostsForQml(posts);
}

QVariantList QmlBridge::searchFeed(const QString& keyword) {
    if (m_currentUserID == 0) { qWarning() << "Error: User not logged in."; return QVariantList(); }

    std::vector<Post> posts = m_feedManager->searchPosts(keyword.toStdString());
    return packagePostsForQml(posts);
}

QVariantList QmlBridge::sortFeed(const QString& criteria, bool ascending) {
    if (m_currentUserID == 0) { qWarning() << "Error: User not logged in."; return QVariantList(); }

    std::vector<Post> posts = m_feedManager->sortPosts(criteria.toStdString(), ascending);
    return packagePostsForQml(posts);
}

void QmlBridge::handleLike(int postID) {
    if (m_currentUserID == 0) { qWarning() << "Error: User not logged in."; return; }

    m_feedManager->handleLike(postID, m_currentUserID);
}

bool QmlBridge::markPostViewed(int postID) {
    return m_currentUserID != 0 && m_userManager->markPostAsViewed(postID, m_currentUserID);
}

QVariantList QmlBridge::getComments(int postID) {
    if (m_currentUserID == 0) { return QVariantList(); }

    // 1. Find the Post using the FeedManager helper
    // Note: You might need to make getPostByID public in FeedManager or add a public wrapper.
    // For now, assuming access via FeedManager:
    Post* post = m_feedManager->getPostByID(postID);

    QVariantList qmlComments;

    if (!post) return qmlComments; // Post not found

    // 2. Iterate through the Post's DoublyLinkedList of Comments
    // We use the traversal method we defined for the DAL logic
    Node<Comment>* current = post->getComments().getHead();

    while (current != nullptr) {
        Comment& c = current->data;

        // Only include non-deleted comments
        if (!c.getIsDeleted()) {
            QVariantMap map;
            map["id"] = c.getID();
            map["authorID"] = c.getAuthorID();
            User* author = m_userManager->getUserByID(c.getAuthorID());
            map["authorUsername"] = author ? QString::fromStdString(author->getUsername()) : "Deleted user";
            map["content"] = QString::fromStdString(c.getContent());
            map["timestamp"] = QString::fromStdString(c.getTimestamp());
            map["canDelete"] = c.getAuthorID() == m_currentUserID;

            qmlComments.append(map);
        }
        current = current->next;
    }

    return qmlComments;
}

bool QmlBridge::addComment(int postID, const QString& content) {
    return m_currentUserID != 0
        && m_feedManager->createComment(postID, m_currentUserID, content.trimmed().toStdString());
}

bool QmlBridge::deleteComment(int postID, int commentID) {
    return m_currentUserID != 0
        && m_feedManager->softDeleteComment(postID, commentID, m_currentUserID);
}

bool QmlBridge::deletePost(int postID) {
    if (m_currentUserID == 0) { qWarning() << "Error: User not logged in."; return false; }

    // Authorization check is handled inside FeedManager
    return m_feedManager->softDeletePost(postID, m_currentUserID);
}

// --- FRIEND ACTIONS ---
bool QmlBridge::addFriend(int friendUserID) {
    if (m_currentUserID == 0) { qWarning() << "Error: User not logged in."; return false; }
    return m_userManager->addFriend(m_currentUserID, friendUserID);
}

bool QmlBridge::removeFriend(int friendUserID) {
    if (m_currentUserID == 0) { qWarning() << "Error: User not logged in."; return false; }
    return m_userManager->removeFriend(m_currentUserID, friendUserID);
}

QVariantList QmlBridge::searchFriends(const QString& keyword) {
    if (m_currentUserID == 0) { qWarning() << "Error: User not logged in."; return QVariantList(); }

    std::vector<User> users = m_userManager->searchFriend(m_currentUserID, keyword.toStdString());

    return packageUsersForQml(users);
}

QVariantList QmlBridge::getUsers(const QString& keyword) {
    if (m_currentUserID == 0) return {};
    return packageUsersForQml(m_userManager->searchUsers(m_currentUserID, keyword.toStdString()));
}

bool QmlBridge::deleteAccount() {
    if (m_currentUserID == 0) return false;
    const int userID = m_currentUserID;
    if (!m_userManager->deleteAccount(userID)) return false;
    logout();
    return true;
}

// --- HISTORY / UNDO ---
bool QmlBridge::undoLastAction() {
    if (m_currentUserID == 0) { qWarning() << "Error: User not logged in."; return false; }

    // The BLL logic will perform the POP and reverse the state
    return m_historyManager->undoLastAction(m_currentUserID);
}

bool QmlBridge::canUndo() const {
    return m_historyManager->canUndo();
}

// Placeholder for currentUsername()
QString QmlBridge::currentUsername() const {
    // 1. Safety Check: Is a user actually logged in?
    if (m_currentUserID == 0) {
        return "Guest";
    }

    // 2. Retrieve User Object
    User* temp = m_userManager->getUserByID(m_currentUserID);

    // 3. Null Check (Prevent crash if user ID is invalid)
    if (temp) {
        // FIX: Convert std::string to QString explicitly
        return QString::fromStdString(temp->getUsername());
    }

    return "Unknown";
}

bool QmlBridge::changePassword(const QString& newPassword) {
    if (m_currentUserID == 0) return false;
    return m_userManager->changePassword(m_currentUserID, newPassword.toStdString());
}


// --- Helper Implementation (Required to make QVariantList work) ---
QVariantList QmlBridge::packagePostsForQml(const std::vector<Post>& posts) {
    QVariantList qmlList;
    for (const auto& post : posts) {
        QVariantMap postMap;
        postMap["id"] = post.getPostID();
        postMap["authorID"] = post.getAuthorID();
        User* author = m_userManager->getUserByID(post.getAuthorID());
        postMap["authorUsername"] = author ? QString::fromStdString(author->getUsername()) : "Deleted user";
        User* currentUser = m_userManager->getUserByID(m_currentUserID);
        postMap["friendPost"] = currentUser && currentUser->isFriend(post.getAuthorID());
        postMap["content"] = QString::fromStdString(post.getContent());
        postMap["timestamp"] = QString::fromStdString(post.getTimestamp());
        postMap["likes"] = post.getLikesCount();
        postMap["isDeleted"] = post.getIsDeleted();
        postMap["liked"] = m_feedManager->hasUserLiked(post.getPostID(), m_currentUserID);
        postMap["commentCount"] = m_feedManager->getCommentCount(post.getPostID());
        postMap["canDelete"] = post.getAuthorID() == m_currentUserID;

        qmlList.append(postMap);
    }
    return qmlList;
}

QVariantList QmlBridge::packageUsersForQml(const std::vector<User>& users) {
    QVariantList qmlList;
    User* currentUser = m_userManager->getUserByID(m_currentUserID);
    for (const User& user : users) {
        QVariantMap map;
        map["id"] = user.getUserID();
        map["username"] = QString::fromStdString(user.getUsername());
        map["isFriend"] = currentUser && currentUser->isFriend(user.getUserID());
        qmlList.append(map);
    }
    return qmlList;
}
