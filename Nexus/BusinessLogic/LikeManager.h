// BusinessLogic/LikeManager.h (Revised)
#ifndef LIKEMANAGER_H
#define LIKEMANAGER_H

#include "Models/PostLikeEntry.h"
#include "DSA/DoublyLinkedList.h" // Our custom DLL

using namespace std;

class LikeManager {
private:
    // The core data structure: A custom DLL storing all PostLikeEntry objects
    DoublyLinkedList<PostLikeEntry> likeData;

public:
    LikeManager() = default;

    // Core Like Management Methods
    // These methods now call likeData.findByID() (O(N) search) first.
    bool recordLike(int postID, int userID);
    bool removeLike(int postID, int userID);
    bool hasUserLiked(int postID, int userID) const;
    PostLikeEntry* getPostEntry(int postID);   // ADD THIS
    void cleanupUser(int userID);
    void cleanupPost(int postID);

    // Retrieval method for DAL serialization
    void initializeData(DoublyLinkedList<PostLikeEntry>& loadedLikes); // Like Manager
    DoublyLinkedList<PostLikeEntry>& getMutableLikeData() { return likeData; }
};

#endif // LIKEMANAGER_H
