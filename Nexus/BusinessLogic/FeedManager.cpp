// BusinessLogic/FeedManager.cpp

#include "FeedManager.h"
#include "../DataAccess/datalinklayer.h"
#include "HistoryManager.h"
#include "UserManager.h"
#include "LikeManager.h"
#include <ctime> // For generating a simple timestamp
#include <sstream> // For string manipulation (not strictly needed here, but good practice)
#include <stdexcept>
#include <vector>
#include <algorithm>
#include <cctype>


// Note: We would also include "UserManager.h" here if we needed to access its implementation,
// but for now, the forward declaration in the header is sufficient.

using namespace std;

namespace {
string currentTimestamp() {
    time_t now = time(nullptr);
    tm* localTime = localtime(&now);
    char buffer[80];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", localTime);
    return buffer;
}
}

void FeedManager::initializeData(DSA_Queue<Post>& loadedPosts) {
    // 1. Swap the empty masterFeedQueue with the loaded one.
    // std::swap is an efficient way to transfer the contents (the array and indices).
    std::swap(masterFeedQueue, loadedPosts);
    int current = masterFeedQueue.getFrontIndex();
    for (int i = 0; i < masterFeedQueue.getCount(); ++i) {
        Node<Comment>* comment = masterFeedQueue.getAt(current).getComments().getHead();
        while (comment != nullptr) {
            nextCommentID = max(nextCommentID, comment->data.getID() + 1);
            comment = comment->next;
        }
        current = (current + 1) % MAX_QUEUE_SIZE;
    }

    // 2. Determine the next available PostID (Highest ID in the loaded queue)
    // NOTE: This requires iterating through the loadedPosts array to find the max ID,
    // which should be done in DataLinkLayer and passed, but for simplicity here,
    // we assume the DAL handles ID tracking.
    // For now, we assume nextPostID is already set to 1 and is managed by createPost.

    cout << "FeedManager initialized with " << masterFeedQueue.getCount()
         << " posts in the Circular Queue." << endl;
}

void FeedManager:: setNextPostID(int id ){
    nextPostID = id;
}

/**
 * Creates a new Post, assigns a unique ID and timestamp, and enqueues it into the master feed.
 * This is the FIFO action for the feed.
 */
void FeedManager::createPost(const string& content, int currentUserID) {
    // 1. Check for Queue Capacity
    if (masterFeedQueue.isFull()) {
        // In a real app, we'd delete the oldest post, but here we throw an error for demonstration.
        throw runtime_error("Feed is at maximum capacity. Cannot add new post.");
    }

    // 2. Generate Metadata (Timestamp)
    // 3. Create the Post Object
    Post newPost(nextPostID, currentUserID, content, currentTimestamp());

    // 4. DSA Action: Enqueue the Post (FIFO)
    masterFeedQueue.enqueue(newPost);

    // 5. Update Bookkeeping
    // The next Post created must have a unique ID.
    nextPostID++;

    // 6. Persistence Trigger (Conceptual)
     dataLinkLayer->rewriteAllPosts(masterFeedQueue);


}

vector<Post> FeedManager::getDisplayFeed(int currentUserID) {

    // 1. Preparation & Setup
    // Get the current user's profile to access their viewedPosts SetList
    User* currentUser = userManager->getUserByID(currentUserID); // Assumes UserManager has this method

    vector<Post> unviewedFriendPosts;
    vector<Post> unviewedOtherPosts;
    vector<Post> viewedFriendPosts;
    vector<Post> viewedOtherPosts;

    if (!currentUser) {
        // Handle error: User not found
        return {};
    }

    // 2. Iteration & Filtering (Linear Traversal of the Circular Buffer)
    // We must iterate through the Queue without dequeuing its contents.

    // NOTE: Since the Queue is a Circular Array, we must create a method in DSA_Queue
    // to safely iterate over its active elements.

    // --- TEMPORARY ITERATION LOGIC (For Implementation) ---
    // A more robust Queue needs an iterator. For now, we simulate safe FIFO traversal:

    int current = masterFeedQueue.getFrontIndex(); // Start at the oldest post index
    for (int i = 0; i < masterFeedQueue.getCount(); ++i) {
        // Get the post reference without modifying the queue
        Post& post = masterFeedQueue.getAt(current);

        // --- Filtering Logic ---

        // A. Filter 1: Soft Delete Check
        if (post.getIsDeleted()) {
            // Skip posts marked for soft deletion (kept for Undo)
            current = (current + 1) % MAX_QUEUE_SIZE;
            continue;
        }

        const bool isFriendPost = currentUser->isFriend(post.getAuthorID());
        if (currentUser->hasViewedPost(post.getPostID())) {
            if (isFriendPost) viewedFriendPosts.push_back(post);
            else viewedOtherPosts.push_back(post);
        } else {
            if (isFriendPost) unviewedFriendPosts.push_back(post);
            else unviewedOtherPosts.push_back(post);
        }

        // Move to the next index in the circular array
        current = (current + 1) % MAX_QUEUE_SIZE;
    }

    vector<Post> displayFeed;
    auto appendNewestFirst = [&displayFeed](const vector<Post>& posts) {
        displayFeed.insert(displayFeed.end(), posts.rbegin(), posts.rend());
    };
    appendNewestFirst(unviewedFriendPosts);
    appendNewestFirst(unviewedOtherPosts);
    appendNewestFirst(viewedFriendPosts);
    appendNewestFirst(viewedOtherPosts);
    return displayFeed;
}



/**
 * Searches the entire master feed queue for posts matching a keyword.
 * Implements a simple O(N) Linear Search over the circular array elements.
 */
vector<Post> FeedManager::searchPosts(const string& keyword) {
    vector<Post> results;

    // Quick check to avoid searching an empty queue
    if (masterFeedQueue.isEmpty()) {
        return results;
    }

    // Prepare the keyword for case-insensitive search (optional but good practice)
    string searchKeyword = keyword;
    transform(searchKeyword.begin(), searchKeyword.end(), searchKeyword.begin(),
              [](unsigned char c) { return std::tolower(c); });

    // 1. Safe Traversal of the Circular Buffer
    int current = masterFeedQueue.getFrontIndex(); // Start index (FIFO order)

    // Iterate 'count' number of times, moving index circularly
    for (int i = 0; i < masterFeedQueue.getCount(); ++i) {

        // Get the Post object reference from the underlying array
        const Post& post = masterFeedQueue.getAt(current);

        // --- Filtering Logic ---

        // Filter 1: Skip soft-deleted posts
        if (post.getIsDeleted()) {
            current = (current + 1) % MAX_QUEUE_SIZE;
            continue;
        }

        // Filter 2 (Search): Check if keyword is found in content (O(N) String Search)
        string postContent = post.getContent();
        transform(postContent.begin(), postContent.end(), postContent.begin(),
                  [](unsigned char c) { return std::tolower(c); });

        if (postContent.find(searchKeyword) != string::npos) {
            // Keyword found! Add the post to the results.
            results.push_back(post);
        }

        // Move to the next index in the circular array
        current = (current + 1) % MAX_QUEUE_SIZE;
    }

    reverse(results.begin(), results.end());
    return results;
}



// --- Helper Functions for Sorting ---

bool comparePosts(const Post& a, const Post& b, const string& criteria, bool ascending) {
    if (criteria == "likes") {
        return ascending ? a.getLikesCount() < b.getLikesCount()
                         : a.getLikesCount() > b.getLikesCount();
    } else if (criteria == "timestamp") {
        return ascending ? a.getTimestamp() < b.getTimestamp()
                         : a.getTimestamp() > b.getTimestamp();
    }
    return false;
}

/**
 * Implements the O(N^2) Insertion Sort algorithm on the feed data.
 */
vector<Post> FeedManager::sortPosts(const std::string& criteria, bool ascending) {
    // 1. Extract Data from Queue (Safe Traversal)
    vector<Post> sortableList;

    if (!masterFeedQueue.isEmpty()) {
        int current = masterFeedQueue.getFrontIndex();
        for (int i = 0; i < masterFeedQueue.getCount(); ++i) {
            const Post& post = masterFeedQueue.getAt(current);

            // Only include non-deleted posts in the sortable list
            if (!post.getIsDeleted()) {
                sortableList.push_back(post);
            }
            current = (current + 1) % MAX_QUEUE_SIZE;
        }
    }

    // N = size of the list we are sorting
    int N = sortableList.size();

    // 2. DSA Action: Insertion Sort Implementation (O(N^2) worst case)
    for (int i = 1; i < N; ++i) {
        Post key = sortableList[i]; // The element to be inserted into the sorted sub-array
        int j = i - 1;

        // Move elements of sortableList[0..i-1], that are greater than key,
        // to one position ahead of their current position.
        while (j >= 0 && comparePosts(key, sortableList[j], criteria, ascending)) {
            sortableList[j + 1] = sortableList[j];
            j = j - 1;
        }
        sortableList[j + 1] = key;
    }

    // 3. Return the sorted vector
    return sortableList;
}


Post* FeedManager::getPostByID(int postID) {
    if (masterFeedQueue.isEmpty()) {
        return nullptr;
    }

    // 1. Safe Traversal of the Circular Buffer (O(N))
    int current = masterFeedQueue.getFrontIndex();

    for (int i = 0; i < masterFeedQueue.getCount(); ++i) {
        // Get the modifiable Post object reference from the underlying array
        Post& post = masterFeedQueue.getAt(current);

        if (post.getPostID() == postID) {
            return &post; // Found it! Return the pointer to the object in the queue.
        }

        current = (current + 1) % MAX_QUEUE_SIZE;
    }

    return nullptr; // Post not found
}

bool FeedManager::softDeletePost(int postID, int currentUserID) {
    // 1. Locate the Post object
    Post* post = getPostByID(postID);

    if (!post) {
        cerr << "Error: Cannot soft delete. Post ID " << postID << " not found." << endl;
        return false;
    }

    // ---AUTHORIZATION CHECK ---
    // Only the post author can delete their post.
    if (post->getAuthorID() != currentUserID) {
        cerr << "Error: User " << currentUserID << " is not authorized to delete Post ID " << postID << endl;
        return false;
    }

    // 2. DSA Action: Update the flag
    post->setDeleted(true);

    // 3. Persistence Trigger
    dataLinkLayer->rewriteAllPosts(masterFeedQueue);

    historyManager->recordAction(POST_DELETE, postID,currentUserID);

    return true;
}

/**
 * Reverses the soft-delete, restoring the post to active status.
 */
bool FeedManager::restorePost(int postID) {
    Post* post = getPostByID(postID);

    if (!post) {
        cerr << "RESTORE ERROR: Post ID " << postID << " not found." << endl;
        return false;
    }

    // 1. Revert the flag
    post->setDeleted(false);

    // 2. Persistence Trigger
    dataLinkLayer->rewriteAllPosts(masterFeedQueue);

    // We do NOT re-record the action, as we are undoing the last action.

    return true;
}

/**
 * Explicitly handles the UNLIKE action (needed for the UNDO LIKE operation).
 */
void FeedManager::handleUnlike(int postID, int currentUserID) {
    setLikeState(postID, currentUserID, false, false);
}

/**
 * Coordinates the like/unlike action between the Post count and the LikeManager's relationship data.
 */
void FeedManager::handleLike(int postID, int currentUserID) {
    setLikeState(postID, currentUserID, !hasUserLiked(postID, currentUserID), true);
}

bool FeedManager::hasUserLiked(int postID, int currentUserID) const {
    return likeManager && likeManager->hasUserLiked(postID, currentUserID);
}

bool FeedManager::setLikeState(int postID, int currentUserID, bool liked, bool recordHistory) {
    Post* post = getPostByID(postID);
    if (!post || !likeManager) return false;

    const bool currentlyLiked = likeManager->hasUserLiked(postID, currentUserID);
    if (currentlyLiked == liked) return false;

    if (liked) {
        post->incrementLikes();
        likeManager->recordLike(postID, currentUserID);
        if (recordHistory && historyManager) historyManager->recordAction(LIKE, postID, currentUserID);
    } else {
        post->decrementLikes();
        likeManager->removeLike(postID, currentUserID);
        if (recordHistory && historyManager) historyManager->recordAction(UNLIKE, postID, currentUserID);
    }

    dataLinkLayer->rewriteAllPosts(masterFeedQueue);
    dataLinkLayer->rewriteAllLikes(likeManager->getMutableLikeData());
    return true;
}

bool FeedManager::createComment(int postID, int currentUserID, const string& content) {
    Post* post = getPostByID(postID);
    if (!post || content.empty()) return false;
    post->addComment(Comment(nextCommentID++, currentUserID, content, currentTimestamp()));
    dataLinkLayer->rewriteAllPosts(masterFeedQueue);
    return true;
}

bool FeedManager::softDeleteComment(int postID, int commentID, int currentUserID) {
    Post* post = getPostByID(postID);
    if (!post) return false;
    Node<Comment>* comment = post->getComments().findByID(commentID);
    if (!comment || comment->data.getAuthorID() != currentUserID) return false;
    comment->data.setDeleted(true);
    dataLinkLayer->rewriteAllPosts(masterFeedQueue);
    return true;
}

int FeedManager::getCommentCount(int postID) const {
    const Post* post = const_cast<FeedManager*>(this)->getPostByID(postID);
    if (!post) return 0;
    int count = 0;
    Node<Comment>* comment = post->getComments().getHead();
    while (comment != nullptr) {
        if (!comment->data.getIsDeleted()) ++count;
        comment = comment->next;
    }
    return count;
}

/**
 * Physically removes all posts authored by a given user ID from the master feed queue.
 * This is achieved by copying all other posts to a new queue structure (rebuilding the array).
 * * This is an O(N) operation, where N is the current size of the queue.
 */
void FeedManager::cleanupPostsByAuthor(int userID) {
    if (masterFeedQueue.isEmpty()) {
        return;
    }

    // 1. Create a temporary new queue (the clean version)
    DSA_Queue<Post> tempQueue;

    int current = masterFeedQueue.getFrontIndex();

    // 2. Iterate Safely and Filter
    for (int i = 0; i < masterFeedQueue.getCount(); ++i) {
        Post& post = masterFeedQueue.getAt(current);

        // If the post does NOT belong to the deleted user, keep it.
        if (post.getAuthorID() != userID) {

            // 3. Rebuild: Enqueue the post into the temporary clean queue
            try {
                tempQueue.enqueue(post);
            } catch (const runtime_error& e) {
                // Should not happen unless MAX_QUEUE_SIZE is too small
                cerr << "CLEANUP ERROR: Destination queue full during rebuild." << endl;
                break;
            }
        } else if (likeManager) {
            likeManager->cleanupPost(post.getPostID());
        }

        // Move to the next index circularly
        current = (current + 1) % MAX_QUEUE_SIZE;
    }

    // 4. Swap the Clean Queue
    // We overwrite the old masterFeedQueue with the new, rebuilt one.
    masterFeedQueue = std::move(tempQueue);

    // 5. Persistence Trigger
    dataLinkLayer->rewriteAllPosts(masterFeedQueue);
    if (likeManager) dataLinkLayer->rewriteAllLikes(likeManager->getMutableLikeData());

    cout << "FEEDMANAGER: Physically removed posts by User ID " << userID << endl;
}

void FeedManager::cleanupLikesByUser(int userID) {
    int current = masterFeedQueue.getFrontIndex();
    for (int i = 0; i < masterFeedQueue.getCount(); ++i) {
        Post& post = masterFeedQueue.getAt(current);
        if (likeManager && likeManager->removeLike(post.getPostID(), userID)) {
            post.decrementLikes();
        }
        current = (current + 1) % MAX_QUEUE_SIZE;
    }
    dataLinkLayer->rewriteAllPosts(masterFeedQueue);
    if (likeManager) dataLinkLayer->rewriteAllLikes(likeManager->getMutableLikeData());
}
