// BusinessLogic/Models/PostLikeEntry.h
#ifndef POSTLIKEENTRY_H
#define POSTLIKEENTRY_H

#include "../DSA/SetList.h" // For storing unique UserIDs
using namespace std;

class PostLikeEntry {
public:
    int postID;
    SetList<int> likedByUsers; // Our custom DSA Set

    // Constructor
    PostLikeEntry(int id) : postID(id) {}

    // Required for DoublyLinkedList search (our custom contract)
    int getID() const { return postID; }
};

#endif // POSTLIKEENTRY_H
