// BusinessLogic/Models/Post.h
#ifndef POST_H
#define POST_H

#include <string>
#include <sstream>
#include "Comment.h"
#include "../DSA/DoublyLinkedList.h" // Path adjusted to reach the DSA folder

using namespace std;

class Post {
private:
    // Core Identity and Content
    int postID;
    int authorID;
    string content;
    string timestamp;

    // Engagement and Status
    int likesCount;
    DoublyLinkedList<Comment> comments; // Our custom DLL holds Comment objects
    bool isDeleted; // Enables soft delete and Undo feature (Stack)

public:
    // Constructor
    Post() : postID(0), authorID(0), likesCount(0), isDeleted(false) {}
    Post(int id, int author, const string& cont, const string& ts)
        : postID(id), authorID(author), content(cont), timestamp(ts),
        likesCount(0), isDeleted(false) {}

    // --- Core Action Methods (Mutators) ---
    void incrementLikes() { likesCount++; }
    void decrementLikes() { if (likesCount > 0) likesCount--; }
    void setDeleted(bool status) { isDeleted = status; }
    void setLikesCount(int count) { likesCount = count; }

    // Comment Management
    void addComment(const Comment& c) { comments.insertAtEnd(c); }
    DoublyLinkedList<Comment>& getComments() { return comments; } // Non-const version
    // NOTE: The logic for deleting/editing a comment will reside in the FeedManager
    // which calls methods on the comments DLL.

    void setComments(const DoublyLinkedList<Comment>& newComments) {
        comments = newComments;
    }

    // --- Getters (Essential for QML Bridge and DAL) ---
    int getPostID() const { return postID; }
    int getAuthorID() const { return authorID; }
    const string& getContent() const { return content; }
    const string& getTimestamp() const { return timestamp; }
    int getLikesCount() const { return likesCount; }
    bool getIsDeleted() const { return isDeleted; }
    const DoublyLinkedList<Comment>& getComments() const { return comments; }
    //DoublyLinkedList<Comment>& getComments();
};

#endif // POST_H
