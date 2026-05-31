// BusinessLogic/HistoryManager.cpp

#include "HistoryManager.h"
#include <iostream>
#include <stdexcept>

// Include necessary headers for dependencies (FeedManager, UserManager)
#include "FeedManager.h"
#include "UserManager.h"

using namespace std;

/**
 * Pops the last recorded action from the stack and reverses its effect on the system.
 * This is the core LIFO operation for the Undo feature.
 */
bool HistoryManager::undoLastAction(int currentUserID) {
    if (undoStack.isEmpty()) {
        cerr << "Error: No actions to undo." << endl;
        return false;
    }

    // 1. DSA Action: POP the last action (LIFO)
    Action lastAction = undoStack.pop();
    if (lastAction.userID != currentUserID) {
        undoStack.push(lastAction);
        return false;
    }

    // 2. Determine the Reversal Logic
    switch (lastAction.type) {

    // --- Undo Deletion ---
    case POST_DELETE: {
        // Reverses the soft delete flag on the Post object.

        // We need a method in FeedManager to reverse the delete action.
        // We assume FeedManager has a 'restorePost' method.
        bool success = feedManager->restorePost(lastAction.targetID);

        if (success) {
            cout << "UNDO: Restored Post ID " << lastAction.targetID << endl;
        } else {
            cerr << "UNDO ERROR: Could not restore deleted post." << endl;
        }
        return success;
    }

    // --- Undo Like/Unlike (Reverses the action) ---
    case LIKE: {
        // The last action was a LIKE. We must reverse it to UNLIKE.
        // We need a method in UserManager (or FeedManager) to specifically remove the like.
        // Since LikeManager handles the relationship, FeedManager coordinates the change.
        feedManager->handleUnlike(lastAction.targetID, lastAction.userID);

        // NOTE: We rely on handleUnlike to trigger the persistence update.
        cout << "UNDO: Unliked Post ID " << lastAction.targetID << endl;
        return true;
    }

    case UNLIKE: {
        // The last action was an UNLIKE. We must reverse it to LIKE.
        feedManager->setLikeState(lastAction.targetID, lastAction.userID, true, false);
        cout << "UNDO: Reliked Post ID " << lastAction.targetID << endl;
        return true;
    }

    default:
        cerr << "UNDO ERROR: Unknown action type." << endl;
        return false;
    }
}

/**
 * Creates an Action struct and pushes it onto the undoStack.
 * This is the core PUSH operation for the Linked List Stack.
 * @param type The ActionType (LIKE, POST_DELETE, etc.).
 * @param targetID The ID of the Post/Comment affected.
 * @param userID The user performing the action.
 */
void HistoryManager::recordAction(ActionType type, int targetID, int userID) {

    // 1. Create the Action object
    Action newAction = {type, targetID, userID};

    // 2. DSA Action: PUSH onto the Stack (O(1) insertion)
    undoStack.push(newAction);

    cout << "HISTORY: Recorded action type " << type << " for target ID " << targetID << endl;
}
