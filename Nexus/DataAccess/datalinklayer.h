// DataAccess/DataLinkLayer.h
#ifndef DATALINKLAYER_H
#define DATALINKLAYER_H

#include <string>
#include <vector>
#include <fstream>
#include "../BusinessLogic/Models/User.h"
#include "../BusinessLogic/Models/Post.h"
#include "../BusinessLogic/Models/PostLikeEntry.h"
#include "../BusinessLogic/DSA/DSA_Queue.h"

using namespace std;

class DataLinkLayer {
private:
    // Folder prefix for the database files
    const string DB_PATH_PREFIX = "Database/";

    // File names
    const string USER_FILE = DB_PATH_PREFIX + "users.txt";
    const string POST_FILE = DB_PATH_PREFIX + "posts.txt";
    const string LIKES_FILE = DB_PATH_PREFIX + "likes.txt";

    // Delimiter
    const char DELIMITER = '|';

    // Helper functions for internal DAL use (forward declarations)
    string serializeUser(const User& user);
    User deserializeUser(const string& line);
    string serializePost(const Post& post);
    Post deserializePost(const string& line);

public:
    DataLinkLayer();

    // --- A. Master Load Operations (Deserialization at Startup) ---

    // Load all users (returns vector and outputs maxID)
    vector<User> loadAllUsers(int& maxID);

    // Loads all posts and populates the DSA queue
    void loadAllPosts(DSA_Queue<Post>& queue, int& maxID);

    // Loads all like relationships (PostID -> SetList<UserID>)
    DoublyLinkedList<PostLikeEntry> loadAllLikes();

    // --- B. Master Save Operations (Serialization at Exit/Change) ---

    // Rewrites all posts
    void rewriteAllPosts(const DSA_Queue<Post>& queue);

    // Rewrites the entire likes file
    void rewriteAllLikes(const DoublyLinkedList<PostLikeEntry>& likeData);

    // Rewrites the entire user file
    void rewriteAllUsers(const vector<User>& users);

};

#endif // DATALINKLAYER_H
