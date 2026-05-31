// BusinessLogic/UserManager.cpp

#include "UserManager.h"
#include <iostream>
#include <algorithm> // Needed for std::find_if (for searching)
#include <cctype>
#include "../DataAccess/datalinklayer.h"
#include "Models/User.h"
#include "FeedManager.h"
#include "LikeManager.h"

using namespace std;

namespace {
bool isValidCredentialField(const string& value) {
    return !value.empty()
        && value.find('|') == string::npos
        && value.find('\n') == string::npos
        && value.find('\r') == string::npos;
}
}

/**
 * Registers a new user account.
 * Implements a search (O(N) linear search) to check for username uniqueness.
 */
bool UserManager::registerUser(const string& username, const string& password) {
    if (!isValidCredentialField(username) || !isValidCredentialField(password)) {
        cerr << "Error: Username or password contains unsupported characters." << endl;
        return false;
    }
    // 1. Check for uniqueness (O(N) Linear Search)
    for (const auto& user : allUsers) {
        if (user.getUsername() == username) {
            // Username already exists
            cerr << "Error: Username '" << username << "' is already taken." << endl;
            return false;
        }
    }

    // 2. Create the new User object
    // Note: nextUserID is the unique ID for persistence
    User newUser(nextUserID, username, password);

    // 3. Add the User to the master list (O(1) insertion)
    allUsers.push_back(newUser);

    // 4. Update the unique ID counter
    nextUserID++;

    // 5. Persistence Trigger (Conceptual)
    dataLinkLayer->rewriteAllUsers(allUsers);

    cout << "User '" << username << "' registered successfully with ID: " << newUser.getUserID() << endl;
    return true;
}

void UserManager::initializeData(const vector<User>& loadedUsers, int maxID) {
    // 1. Populate the master list (copy or move data from the loaded vector)
    allUsers = loadedUsers;

    // 2. Set the ID counter using the maximum ID found in the file
    setNextUserIDCounter(maxID);

    cout << "UserManager initialized with " << allUsers.size()
         << " users. Next available ID: " << nextUserID << endl;
}

/**
 * Authenticates a user and returns a pointer to the User object upon success.
 * Implements a search (O(N) linear search) to find the user.
 */
User* UserManager::login(const string& username, const string& password) {
    // 1. Search for the user by username (O(N) Linear Search)
    for (auto& user : allUsers) { // Use auto& to get a modifiable reference
        if (user.getUsername() == username) {
            // Found the user

            // 2. Authentication Check
            if (user.authenticate(password)) {
                cout << "Login successful for user: " << username << endl;
                return &user; // Return pointer to the authenticated user object
            } else {
                cerr << "Error: Invalid password for user: " << username << endl;
                return nullptr; // Authentication failed
            }
        }
    }

    // 3. User Not Found
    cerr << "Error: User '" << username << "' not found." << endl;
    return nullptr;
}

bool UserManager::changePassword(int userID, const string& newPass) {
    if (!isValidCredentialField(newPass)) return false;
    User* user = getUserByID(userID);
    if (user) {
        user->setPassword(newPass);
        // CRITICAL: Save the change to the text file immediately
        dataLinkLayer->rewriteAllUsers(allUsers);
        return true;
    }
    return false;
}

bool UserManager::markPostAsViewed(int postID, int userID) {
    User* user = getUserByID(userID);
    if (!user || user->hasViewedPost(postID)) return false;
    user->markPostAsViewed(postID);
    dataLinkLayer->rewriteAllUsers(allUsers);
    return true;
}

void UserManager::unmarkPostAsViewed(int postID, int userID) {
    User* user = getUserByID(userID);
    if (!user) return;
    SetList<int> viewedPosts = user->getViewedPosts();
    if (!viewedPosts.removeByID(postID)) return;
    user->setViewedPosts(viewedPosts);
    dataLinkLayer->rewriteAllUsers(allUsers);
}

/**
 * Helper function to search for a user by their ID.
 * Returns a pointer to the User object or nullptr if not found.
 * NOTE: This is a linear search (O(N)).
 */
User* UserManager::getUserByID(int userID) {
    for (auto& user : allUsers) {
        if (user.getUserID() == userID) {
            return &user; // Return pointer to the user object
        }
    }
    return nullptr;
}


/**
 * Adds a new friend to the current user's friends list (Doubly Linked List DSA).
 * Ensures both users exist and the friendship is not a duplicate.
 */
bool UserManager::addFriend(int currentUserID, int friendUserID) {
    // 1. Validation: Ensure both users exist
    User* currentUser = getUserByID(currentUserID);
    User* friendUser = getUserByID(friendUserID);

    if (!currentUser || !friendUser) {
        cerr << "Error: Invalid user ID provided for adding friend." << endl;
        return false;
    }

    if (currentUserID == friendUserID) {
        cerr << "Error: Cannot add self as a friend." << endl;
        return false;
    }

    // 2. Check for Duplicates (DSA Action: Linked List Search)
    // We rely on the custom search method of our DoublyLinkedList
    if (currentUser->getFriendsList().findByID(friendUserID) != nullptr) {
        cerr << "User " << friendUserID << " is already a friend." << endl;
        return false;
    }

    // 3. DSA Action: Insert the friendUserID into the current user's DLL
    // This calls the custom DoublyLinkedList<int>::insertAtEnd logic.
    currentUser->addFriend(friendUserID);
    friendUser->addFriend(currentUserID);

    // 4. Persistence Trigger (Conceptual)
    dataLinkLayer->rewriteAllUsers(allUsers);


    cout << "User " << friendUserID << " added as friend to user " << currentUserID << endl;
    return true;
}


bool UserManager::removeFriend(int currentUserID, int friendUserID) {
    // 1. Validation: Ensure both users exist
    User* currentUser = getUserByID(currentUserID);
    User* friendUser = getUserByID(friendUserID); // Need to check existence even if not changing their list

    if (!currentUser || !friendUser) {
        cerr << "Error: Invalid user ID provided for removing friend." << endl;
        return false;
    }

    // 2. DSA Action: Remove the friendUserID from the current user's DLL
    // This calls the custom DoublyLinkedList<int>::removeByID logic.
    bool removed = currentUser->getFriendsList().removeByID(friendUserID);

    if (!removed) {
        cerr << "User " << friendUserID << " was not found in the friend list." << endl;
        return false;
    }
    friendUser->removeFriend(currentUserID);

    // 3. Persistence Trigger: Rewrite the entire user file
    dataLinkLayer->rewriteAllUsers(allUsers);

    // NOTE: HistoryManager would record the removal here (e.g., REMOVE_FRIEND action).

    cout << "User " << friendUserID << " removed from friend list of user " << currentUserID << endl;
    return true;
}

vector<User> UserManager::searchFriend(int currentUserID, const string& keyword) {
    vector<User> results;
    User* currentUser = getUserByID(currentUserID);

    if (!currentUser) {
        return results;
    }

    string searchKeyword = keyword;
    transform(searchKeyword.begin(), searchKeyword.end(), searchKeyword.begin(),
              [](unsigned char c) { return std::tolower(c); });

    // 1. O(N) Search Loop on ALL users
    for (const User& potentialFriend : allUsers) {
        // A. Skip the current user and deleted users
        if (potentialFriend.getUserID() == currentUserID) continue;

        // B. Check if username contains the keyword
        string potentialUsername = potentialFriend.getUsername();
        transform(potentialUsername.begin(), potentialUsername.end(), potentialUsername.begin(),
                  [](unsigned char c) { return std::tolower(c); });

        if (potentialUsername.find(searchKeyword) != string::npos) {

            // 2. Check Friendship Status (DSA Action: Linked List Search)
            // We use the custom search method of the user's DLL.
            if (currentUser->getFriendsList().findByID(potentialFriend.getID()) != nullptr) {
                // Keyword found AND they are confirmed to be a friend
                results.push_back(potentialFriend);
            }
        }
    }

    return results;
}

vector<User> UserManager::searchUsers(int currentUserID, const string& keyword) {
    vector<User> results;
    string searchKeyword = keyword;
    transform(searchKeyword.begin(), searchKeyword.end(), searchKeyword.begin(),
              [](unsigned char c) { return std::tolower(c); });

    for (const User& user : allUsers) {
        if (user.getUserID() == currentUserID) continue;
        string username = user.getUsername();
        transform(username.begin(), username.end(), username.begin(),
                  [](unsigned char c) { return std::tolower(c); });
        if (username.find(searchKeyword) != string::npos) results.push_back(user);
    }
    return results;
}

bool UserManager::deleteAccount(int userID) {
    // 1. Locate the user in the master vector
    auto it = allUsers.begin();
    int indexToRemove = -1;

    for (int i = 0; it != allUsers.end(); ++it, ++i) {
        if (it->getUserID() == userID) {
            indexToRemove = i;
            break;
        }
    }

    if (indexToRemove == -1) {
        cerr << "Error: Cannot delete. User ID " << userID << " not found." << endl;
        return false;
    }

    // 2. Cross-Manager Cleanup (Maintaining Referential Integrity)

    // A. Clean up Posts (Soft-delete all posts made by this user)
    // Assumes FeedManager has a method for this cleanup.
    feedManager->cleanupPostsByAuthor(userID);
    feedManager->cleanupLikesByUser(userID);

    // B. Clean up Likes (Remove all likes made BY this user and TO this user's posts)
    // Assumes LikeManager has a complex cleanup method.
    likeManager->cleanupUser(userID);

    // C. Clean up Friend Lists (Remove this user's ID from EVERY other user's DLL)
    for (User& user : allUsers) {
        if (user.getUserID() != userID) {
            user.removeFriend(userID); // Calls DLL removeByID, handles if not present
        }
    }

    // D. Clean up Viewed History (Removes this user's viewing history file)
    // Assumes a method exists to clear this user's data.
    // dataLinkLayer->cleanupViewedHistoryForUser(userID);

    // 3. Physical Removal from Master List (O(N) vector erase)
    allUsers.erase(allUsers.begin() + indexToRemove);

    // 4. Persistence Trigger: Rewrite All Files
    dataLinkLayer->rewriteAllUsers(allUsers);
    dataLinkLayer->rewriteAllPosts(feedManager->getMasterQueue()); // Assuming getter exists
    dataLinkLayer->rewriteAllLikes(likeManager->getMutableLikeData());

    // NOTE: HistoryManager cleanup is not needed as history is session-only.

    cout << "Account and all associated data for User ID " << userID << " successfully deleted." << endl;
    return true;
}
