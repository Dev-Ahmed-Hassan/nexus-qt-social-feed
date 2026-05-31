// BusinessLogic/FeedManager.h
#ifndef FEEDMANAGER_H
#define FEEDMANAGER_H

#include <string>
#include <vector>
#include "Models/Post.h"
#include "DSA/DSA_Queue.h" // Our custom Circular Buffer
#include "../DataAccess/datalinklayer.h"
// #include "UserManager.h" (Forward declaration is better here)

using namespace std;

// Forward declaration to break the circular dependency between managers
class UserManager;
class DataLinkLayer;
class HistoryManager;
class LikeManager;

class FeedManager {
private:
    DSA_Queue<Post> masterFeedQueue; // The Circular Buffer holding all Post objects
    int nextPostID;                  // Tracks the ID for the next new post
    UserManager* userManager;        // Dependency: To get User info (name, etc.)
    DataLinkLayer* dataLinkLayer;
    HistoryManager* historyManager;
    LikeManager* likeManager;
    int nextCommentID;

public:
    // Constructor
    FeedManager(UserManager* manager)
        : userManager(manager), dataLinkLayer(nullptr), likeManager(nullptr),
        historyManager(nullptr), nextPostID(1), nextCommentID(1) {}

    void initializeData(DSA_Queue<Post>& loadedPosts); // Feed Manager

    // --- NEW SETTERS TO INJECT DEPENDENCIES ---
    void setDataLinkLayer(DataLinkLayer* dal) { dataLinkLayer = dal; }
    void setLikeManager(LikeManager* lm) { likeManager = lm; }
    void setHistoryManager(HistoryManager* hm) { historyManager = hm; }
    void setNextPostID(int id );

    DSA_Queue<Post> getMasterQueue(){return masterFeedQueue;}

    // --- Core Action Methods (Module 2 & 3) ---
    void createPost(const string& content, int currentUserID); // Enqueues new Post
    bool softDeletePost(int postID, int currentUserID);      // Sets isDeleted=true flag
    bool restorePost(int postID);
    Post* getPostByID(int postID);                           // Finds Post object (O(N) search)
    void cleanupPostsByAuthor(int userID);
    void cleanupLikesByUser(int userID);
    void handleUnlike(int postID, int currentUserID);
    bool createComment(int postID, int currentUserID, const string& content);
    bool softDeleteComment(int postID, int commentID, int currentUserID);
    int getCommentCount(int postID) const;
    bool hasUserLiked(int postID, int currentUserID) const;
    bool setLikeState(int postID, int currentUserID, bool liked, bool recordHistory);

    // --- Feed Retrieval & Filtering (Module 3 & 5) ---
    vector<Post> getDisplayFeed(int currentUserID);      // Gets feed, filtering soft-deleted/viewed posts
    vector<Post> searchPosts(const string& keyword);    // Implements keyword **Search** (O(N))
    vector<Post> sortPosts(const string& criteria, bool ascending);     // Implements feed **Sort** (e.g., by date or likes)

    // --- Comment/Like Coordination ---
    void handleLike(int postID, int currentUserID); // Coordinates with LikeManager

};

#endif // FEEDMANAGER_H
