// BusinessLogic/HistoryManager.h
#ifndef HISTORYMANAGER_H
#define HISTORYMANAGER_H

#include <string>
#include "DSA/DSA_Stack.h"
// Forward declarations for managers needed to PERFORM the undo action
class FeedManager;
class UserManager;

// BusinessLogic/HistoryManager.h (Snippet)
enum ActionType { LIKE, UNLIKE, POST_DELETE };

struct Action {
    ActionType type;
    int targetID;  // ID of the Post or Comment affected
    int userID;    // User who performed the action
    // We could add more complex state data if needed later
};


class HistoryManager {
private:
    DSA_Stack<Action> undoStack; // The LIFO Stack of user actions
    FeedManager* feedManager;   // Dependency: To undo post actions
    UserManager* userManager;   // Dependency: To undo user/like actions

public:
    HistoryManager(FeedManager* fm, UserManager* um)
        : feedManager(fm), userManager(um) {}

    // Core Module 4 Methods
    void recordAction(ActionType type, int targetID, int userID); // PUSH to stack
    bool undoLastAction(int currentUserID);                       // POP from stack and reverse effect

    // Status
    bool canUndo() const { return !undoStack.isEmpty(); }

    // NOTE: The implementation of undoLastAction() will be complex, using a switch statement
    // to call the reverse method on the appropriate manager (e.g., FeedManager).
};

#endif // HISTORYMANAGER_H
