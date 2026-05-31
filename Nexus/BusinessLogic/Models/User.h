// BusinessLogic/Models/User.h
#ifndef USER_H
#define USER_H

#include <string>
#include "../DSA/SetList.h"
#include "../DSA/DoublyLinkedList.h" // For the Friends List DSA requirement

using namespace std;

class User {
private:
    // Core Identity and Authentication
    int userID;
    string username;
    string passwordHash;

    // DSA Requirement 1: Friends List (Linked List of User IDs)
    DoublyLinkedList<int> friendsList;

    // New Feature Requirement 2: Personalized Feed Tracking
    SetList<int> viewedPosts; // Stores PostIDs the user has already seen

public:
    // Constructor
    User(int id, const string& user, const string& hash)
        : userID(id), username(user), passwordHash(hash) {}

    // --- Authentication and Management ---
    bool authenticate(const string& hash) const { return passwordHash == hash; }

    // --- Friends List Methods (Using our DLL) ---
    void addFriend(int friendID) { friendsList.insertAtEnd(friendID); }
    void setPassword(const string& newPass) { passwordHash = newPass; }
    bool removeFriend(int friendID) { return friendsList.removeByID(friendID); }
    bool isFriend(int friendID) const {
        return friendsList.findByID(friendID) != nullptr;
    }

    // --- Personalized Feed Methods ---
    // Uses our custom SetList implementation
    void markPostAsViewed(int postID) { viewedPosts.insertUnique(postID); }
    bool hasViewedPost(int postID) const { return viewedPosts.contains(postID); }
    void setViewedPosts(const SetList<int>& newPosts) {
        viewedPosts = newPosts;
    }

    // --- Getters ---
    int getID() const { return userID; }
    int getUserID() const {return userID;}
    const string& getUsername() const { return username; }
    DoublyLinkedList<int>& getFriendsList() { return friendsList; }
    const SetList<int>& getViewedPosts() const { return viewedPosts; }
    //SetList<int>& viewedPosts = user.getViewedPosts();
    const string& getPasswordHash() const { return passwordHash; }
    const DoublyLinkedList<int>& getFriendsList() const { return friendsList; }
};

#endif // USER_H
