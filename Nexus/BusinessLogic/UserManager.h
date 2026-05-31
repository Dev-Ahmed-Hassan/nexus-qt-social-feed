// BusinessLogic/UserManager.h
#ifndef USERMANAGER_H
#define USERMANAGER_H

#include <string>
#include <vector>
#include "Models/User.h"
// #include "LikeManager.h" & #include "FeedManager.h" (Use forward declarations)

using namespace std;

// Forward declarations to break circular dependencies
class LikeManager;
class FeedManager;
class DataLinkLayer;

class UserManager {
private:
    vector<User> allUsers;      // Master list of all User objects
    int nextUserID;             // Tracks the ID for the next new user
    LikeManager* likeManager;   // Dependency for cleanup
    FeedManager* feedManager;   // Dependency for cleanup
    DataLinkLayer* dataLinkLayer;

public:
    // Constructor
    UserManager(LikeManager* lm)
        : likeManager(lm), feedManager(nullptr), nextUserID(1) {}

    void initializeData(const vector<User>& loadedUsers, int maxID); // User Manager

    void setNextUserIDCounter(int maxID) {
        nextUserID = maxID + 1;
    }

    void setFeedManager(FeedManager* fm) { feedManager = fm; }
    void setDataLinkLayer(DataLinkLayer* dl) {dataLinkLayer = dl;}

    // --- Authentication & Account Management (Module 1) ---
    bool registerUser(const string& username, const string& password);
    User* login(const string& username, const string& password);      // Returns User pointer on success
    bool deleteAccount(int userID);                                  // Removes user and cleans up their data

    void unmarkPostAsViewed(int postID, int userID);
    bool markPostAsViewed(int postID, int userID);
    bool changePassword(int userID, const string& newPass);

    // --- Friends List Operations (Module 1 - Linked List) ---
    bool addFriend(int currentUserID, int friendUserID);
    bool removeFriend(int currentUserID, int friendUserID);

    // --- Retrieval & Search (Module 5) ---
    User* getUserByUsername(const string& username); // O(N) Linear Search
    User* getUserByID(int userID);                   // O(1) Index-based retrieval (if sorted by ID)
    vector<User> searchFriend(int currentUserID, const string& keyword); // Implements keyword **Search**
    vector<User> searchUsers(int currentUserID, const string& keyword);

};

#endif // USERMANAGER_H
