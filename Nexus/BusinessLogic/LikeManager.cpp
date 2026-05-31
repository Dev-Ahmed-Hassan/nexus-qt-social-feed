// BusinessLogic/LikeManager.cpp

#include "LikeManager.h"
#include <iostream>

using namespace std;

void LikeManager::initializeData(DoublyLinkedList<PostLikeEntry>& loadedLikes) {
    // 1. Swap the empty master like data DLL with the loaded one.
    std::swap(likeData, loadedLikes);

    cout << "LikeManager initialized with " << likeData.size()
         << " unique post-like entries." << endl;
}

/**
 * Internal helper to find the PostLikeEntry object in the master DLL.
 * @return Pointer to the PostLikeEntry if found, or nullptr.
 */
PostLikeEntry* LikeManager::getPostEntry(int postID) {
    // Uses the O(N) search logic implemented in our custom DoublyLinkedList.
    Node<PostLikeEntry>* node = likeData.findByID(postID);

    if (node != nullptr) {
        return &(node->data); // Return pointer to the PostLikeEntry object
    }
    return nullptr;
}

bool LikeManager::hasUserLiked(int postID, int userID) const {
    // 1. Find the PostLikeEntry (O(N) search on the master DLL)
    PostLikeEntry* entry = const_cast<LikeManager*>(this)->getPostEntry(postID);

    if (entry == nullptr) {
        return false; // No one has liked this post yet.
    }

    // 2. Search the internal SetList (O(N) search in our custom SetList)
    return entry->likedByUsers.contains(userID);
}

/**
 * Records a new like relationship. Inserts the UserID into the Post's SetList.
 */
bool LikeManager::recordLike(int postID, int userID) {
    PostLikeEntry* entry = getPostEntry(postID);

    if (entry == nullptr) {
        // Case 1: Post has no likes yet. Create a new entry and insert it into the master DLL.
        PostLikeEntry newEntry(postID);
        newEntry.likedByUsers.insertUnique(userID); // Insert the first like
        likeData.insertAtEnd(newEntry);
        return true;
    } else {
        // Case 2: Entry exists. Insert the UserID into the existing SetList.
        // insertUnique ensures the user can't like it twice.
        return entry->likedByUsers.insertUnique(userID);
    }
}

/**
 * Removes an existing like relationship. Removes the UserID from the Post's SetList.
 */
bool LikeManager::removeLike(int postID, int userID) {
    PostLikeEntry* entry = getPostEntry(postID);

    if (entry == nullptr) {
        return false; // No entry exists, so cannot remove a like.
    }

    // Attempt to remove the user ID from the SetList
    return entry->likedByUsers.removeByID(userID);

}

/**
 * Removes all trace of a deleted user from the like relationships.
 * This function handles both removing the user's likes and cleaning up empty entries.
 */
void LikeManager::cleanupUser(int userID) {

    // We must use a safe traversal loop that allows deletion of the current node.
    Node<PostLikeEntry>* currentEntry = likeData.getHead();
    Node<PostLikeEntry>* nextEntry = nullptr;

    int entriesRemoved = 0;

    // 1. Traverse and Clean Internal SetLists
    while (currentEntry != nullptr) {
        nextEntry = currentEntry->next; // Save the next pointer before potentially deleting current

        PostLikeEntry& entry = currentEntry->data;

        // A. Remove the User's ID from the internal SetList (DSA Action)
        entry.likedByUsers.removeByID(userID);

        // B. Check if the entry is now empty (Cleanup Logic)
        if (entry.likedByUsers.isEmpty()) {

            // 2. Physical Deletion from Master DLL
            // We physically remove the entire entry node from the master likeData DLL.
            // NOTE: We must ensure this deletion logic does not rely on findByID(postID)
            // as we already have the 'currentEntry' pointer.

            // We use the direct deletion logic provided by the DLL (needs a custom method
            // for deletion by Node pointer, but for simplicity, we rely on removeByID
            // since we have the postID).

            likeData.removeByID(entry.postID);
            entriesRemoved++;
        }

        currentEntry = nextEntry; // Move to the saved next pointer
    }

    // 3. Persistence Trigger
    // We assume the caller (UserManager) will save the likeData, but we can call it here for safety.
    // dataLinkLayer->rewriteAllLikes(likeData);

    cout << "LIKEMANAGER: Cleaned up User ID " << userID << " and removed " << entriesRemoved << " empty post entries." << endl;
}

void LikeManager::cleanupPost(int postID) {
    likeData.removeByID(postID);
}
