// DataAccess/DataLinkLayer.cpp
#include "datalinklayer.h"
#include <sstream>
#include <stdexcept>
#include <iostream>
#include <fstream>
#include <algorithm> // For max
#include <filesystem>
#include <iomanip>
#include <QDebug>
#include <QString>

using namespace std;

namespace {
string encodeText(const string& value) {
    ostringstream encoded;
    encoded << hex << uppercase;
    for (unsigned char c : value) {
        if (c == '%' || c == '|' || c == ',' || c == '-' || c == '\n' || c == '\r') {
            encoded << '%' << setw(2) << setfill('0') << static_cast<int>(c);
        } else {
            encoded << c;
        }
    }
    return encoded.str();
}

string decodeText(const string& value) {
    string decoded;
    for (size_t i = 0; i < value.size(); ++i) {
        if (value[i] == '%' && i + 2 < value.size()) {
            int code = 0;
            istringstream hexCode(value.substr(i + 1, 2));
            if (hexCode >> hex >> code) {
                decoded += static_cast<char>(code);
                i += 2;
                continue;
            }
        }
        decoded += value[i];
    }
    return decoded;
}
}

DataLinkLayer::DataLinkLayer() {
    std::filesystem::create_directories(DB_PATH_PREFIX);
    ofstream userFile(USER_FILE, ios::app);
    ofstream postFile(POST_FILE, ios::app);
    ofstream likesFile(LIKES_FILE, ios::app);
}


// ======================   USER DATA PROCESSING !!! =======================================


/**
 * Serializes a User object into a delimited string for saving to users.txt.
 * Format: UserID|Username|PasswordHash|FriendsListIDs|ViewedPostIDs
 */
string DataLinkLayer::serializeUser(const User& user)  {
    stringstream ss;

    // --- 1. Serialize Basic Fields (Required for all users) ---
    ss << user.getUserID() << DELIMITER;
    ss << user.getUsername() << DELIMITER;
    ss << user.getPasswordHash() << DELIMITER;

    // --- 2. Serialize Friends List (Custom Doubly Linked List) ---
    // The DLL stores User IDs (int). We need to extract them and serialize them
    // as a comma-separated list within the pipe-delimited string.

    const DoublyLinkedList<int>& friends = user.getFriendsList();
    bool firstFriend = true;

    Node<int>* currentFriend = friends.getHead();
    while (currentFriend != nullptr) {
        if (!firstFriend) {
            ss << ","; // Use comma to separate IDs within the list
        }
        ss << currentFriend->data;
        currentFriend = currentFriend->next;
        firstFriend = false;
    }
    ss << DELIMITER; // Close the friends list section

    // --- 3. Serialize Viewed Posts (Custom SetList) ---

    const SetList<int>& viewed = user.getViewedPosts();
    bool firstViewed = true;

    SetNode<int>* currentViewed = viewed.getHead();
    while (currentViewed != nullptr) {
        if (!firstViewed) {
            ss << ",";
        }
        ss << currentViewed->data;
        currentViewed = currentViewed->next;
        firstViewed = false;
    }

    // No delimiter here, as this is the last field

    return ss.str();
}

/*
Example output format:
42|SenpaiDev|passwordhash123|101,102,103,104|5,6,7
*/


// Forward declaration of a helper function for parsing comma-separated lists
void parseIDList(const string& listString, DoublyLinkedList<int>& dll);
void parseIDList(const string& listString, SetList<int>& sl);


/**
 * Deserializes a delimited string line back into a User object.
 * Format: UserID|Username|PasswordHash|FriendsListIDs|ViewedPostIDs
 */
User DataLinkLayer::deserializeUser(const string& line)  {
    stringstream ss(line);
    string segment;
    vector<string> fields;

    // 1. Extract the main pipe-separated fields
    // This loop reads segments separated by the DELIMITER ('|')
    while (getline(ss, segment, DELIMITER)) {
        fields.push_back(segment);
    }

    if (fields.size() < 3) {
        throw runtime_error("Error parsing user line: Too few fields.");
    }

    // 2. Extract Basic Fields and Construct the User Object
    int userID = stoi(fields[0]);
    string username = fields[1];
    string passwordHash = fields[2];

    // Construct the User object with basic data (DLL/SetList are empty for now)

    User user(userID, username, passwordHash);

    // 3. Deserialize Friends List (Field 3) - CORRECTED
    if(fields.size() >= 4){
        DoublyLinkedList<int>& friendsList = user.getFriendsList();
        parseIDList(fields[3], friendsList);
    }
    // 4. Deserialize Viewed Posts (Field 4) - CORRECTED
    //SetList<int>& viewedPosts = user.getViewedPosts();
    // 1. Make a copy of the const list

    if(fields.size() == 5){
        SetList<int> viewedPostsCopy = user.getViewedPosts(); // copies the data

        parseIDList(fields[4], viewedPostsCopy);
        user.setViewedPosts(viewedPostsCopy);
    }
    return user;

}


// --- Implementation of the Helper Parsing Function ---

/**
 * Helper function to parse a comma-separated string of IDs and insert them into a DLL.
 */
void parseIDList(const string& listString, DoublyLinkedList<int>& dll) {
    if (listString.empty()) return;

    stringstream ss(listString);
    string idStr;

    while (getline(ss, idStr, ',')) {
        if (!idStr.empty()) {
            try {
                int id = stoi(idStr);
                dll.insertAtEnd(id); // Calls our custom DLL insertion logic
            } catch (const std::exception& e) {
                // Handle non-integer values if necessary
            }
        }
    }
}

/**
 * Helper function to parse a comma-separated string of IDs and insert them into a SetList.
 */
void parseIDList(const string& listString, SetList<int>& sl) {
    if (listString.empty()) return;

    stringstream ss(listString);
    string idStr;

    while (getline(ss, idStr, ',')) {
        if (!idStr.empty()) {
            try {
                int id = stoi(idStr);
                sl.insertUnique(id); // Calls our custom SetList insertion logic
            } catch (const std::exception& e) {
                // Handle non-integer values if necessary
            }
        }
    }
}

/**
 * Loads all user data from the users.txt file and returns a vector of User objects.
 * This function handles the file opening, reading, and delegates deserialization.
 */
vector<User> DataLinkLayer::loadAllUsers(int& maxID) {
    vector<User> loadedUsers;
    ifstream inputFile(USER_FILE); // Open the users.txt file
    string line;
    maxID = 0; // To track the highest existing UserID

    // 1. File Handling Check
    if (!inputFile.is_open()) {
        cerr << "Warning: User file not found or could not be opened. Starting with empty user data." << endl;
        return loadedUsers; // Return empty list, and BLL will start ID counter at 1.
    }

    // 2. Read and Deserialize Loop
    while (getline(inputFile, line)) {
        if (line.empty()) continue;

        try {
            // A. Deserialize the complex User object from the line
            User user = deserializeUser(line);

            // B. Add the fully reconstructed object to the list
            loadedUsers.push_back(user);

            // C. Bookkeeping: Track the highest ID found
            maxID = max(maxID, user.getUserID());

        } catch (const exception& e) {
            cerr << "Error deserializing user line: " << e.what() << ". Line skipped." << endl;
        }
    }

    // 3. File Cleanup
    inputFile.close();

    // NOTE: In the final application, the BLL (UserManager) needs this maxID
    // to set its nextUserID counter to maxID + 1. We will need to return maxID
    // or set it in a manager object (which is cleaner).
    // For now, we return the vector, and the UserManager will handle the ID tracking.

    return loadedUsers;
}




// =============================  POSTS DATA PROCESSING!!! ===============================================


// DataAccess/DataLinkLayer.cpp (Add this helper function)

// Helper function to parse a comma-separated string of comment contents
void parseCommentList(const string& listString, DoublyLinkedList<Comment>& dll);
//void DataLinkLayer::parseCommentList(const string& listString, DoublyLinkedList<Comment>& dll);






// DataAccess/datalinklayer.cpp

Post DataLinkLayer::deserializePost(const string& line) {
    stringstream ss(line);
    string segment;
    vector<string> fields;

    // 1. Extract the main pipe-separated fields (assuming 7 fields total)
    while (getline(ss, segment, DELIMITER)) {
        fields.push_back(segment);
    }

    if (fields.size() < 6) {
        throw runtime_error("Error parsing post line: Too few fields.");
    }



    // 2. Extract Fields and Construct the Post Object
    int postID = stoi(fields[0]);
    int authorID = stoi(fields[1]);
    string content = decodeText(fields[2]);
    string timestamp = fields[3];
    int likesCount = stoi(fields[4]);
    bool isDeleted = (fields[5] == "1" || fields[5] == "TRUE"); // Convert text to bool

    // Construct the Post object
    Post post(postID, authorID, content, timestamp);

    // 3. Populate Post Status and Comments
    post.setLikesCount(likesCount); // Assumes a setter is added to Post.h
    post.setDeleted(isDeleted);

    // Get the modifiable reference to the comments DLL
    if (fields.size() >= 7)
    {
        DoublyLinkedList<Comment> comments = post.getComments();

        // Deserialize Comments (Field 6) using a helper
        parseCommentList(fields[6], comments);
        post.setComments(comments);
    }


    return post;
}

// DataAccess/DataLinkLayer.cpp (Add this function definition)

/**
 * Loads all post data from posts.txt and populates the master feed queue (DSA_Queue).
 * Posts are naturally loaded in FIFO order as they appear sequentially in the file.
 */
void DataLinkLayer::loadAllPosts(DSA_Queue<Post>& queue, int& maxID) {
    ifstream inputFile(POST_FILE); // Open the posts.txt file
    string line;
    maxID = 0;

    if (!inputFile.is_open()) {
        cerr << "Warning: Post file not found or could not be opened. Starting with empty post data." << endl;
        return;
    }

    // Read and Deserialize Loop
    while (getline(inputFile, line)) {
        if (line.empty()) continue;

        try {
            // Deserialize the complex Post object
            Post post = deserializePost(line);

            // DSA Action: Enqueue the Post (FIFO)
            queue.enqueue(post); // Calls our custom Circular Array Queue logic

            maxID = max(maxID, post.getPostID());

        } catch (const exception& e) {
            cerr << "Error deserializing post line: " << e.what() << ". Line skipped." << endl;
        }
    }

    inputFile.close();
}

/**
 * Serializes a single Post object into a delimited string for saving to posts.txt.
 * Format: PostID|AuthorID|Content|Timestamp|LikesCount|IsDeleted|Comment1_ID,Comment2_ID,...
 */
string DataLinkLayer::serializePost(const Post& post) {
    stringstream ss;

    // --- 1. Serialize Basic Fields and Status ---
    ss << post.getPostID() << DELIMITER;
    ss << post.getAuthorID() << DELIMITER;
    ss << encodeText(post.getContent()) << DELIMITER;
    ss << post.getTimestamp() << DELIMITER;
    ss << post.getLikesCount() << DELIMITER;

    // Convert bool to integer (0 or 1) for file storage simplicity
    ss << (post.getIsDeleted() ? 1 : 0) << DELIMITER;

    // --- 2. Serialize Comments (Custom Doubly Linked List) ---
    // The DLL holds Comment objects. We need to serialize the key fields of each comment.

    const DoublyLinkedList<Comment>& comments = post.getComments();
    bool firstComment = true;

    // NOTE: This requires using the custom DLL's structure for traversal.
    // We rely on the getHead() method we discussed adding.

    Node<Comment>* currentComment = comments.getHead(); // Assuming getHead() getter exists in DLL
    while (currentComment != nullptr) {
        if (!firstComment) {
            ss << ","; // Use comma to separate Comment entries
        }

        // Serialize the essential Comment fields needed for reconstruction:
        // Format: CommentID-AuthorID-IsDeleted-Content-Timestamp
        ss << currentComment->data.getID() << "-"
           << currentComment->data.getAuthorID() << "-"
           << (currentComment->data.getIsDeleted() ? 1 : 0) << "-"
           << encodeText(currentComment->data.getContent()) << "-"
           << encodeText(currentComment->data.getTimestamp());

        currentComment = currentComment->next;
        firstComment = false;
    }

    // No final DELIMITER needed, as this is the last field.

    return ss.str();
}

/*
Example output line in posts.txt:
101|42|Finished DSA|2025-11-20 13:00:00|50|0|1-55-0-Great work!,2-60-1-Toxic comment (soft deleted)
*/



/**
 * Helper function to parse a string of comma-separated Comment entries and insert them
 * into a DoublyLinkedList<Comment>.
 * Format of each entry: CommentID-AuthorID-IsDeleted-Content
 */
 //void parseCommentList(const string& listString, DoublyLinkedList<Comment>& dll);
void parseCommentList(const string& listString, DoublyLinkedList<Comment>& dll){
    if (listString.empty()) return;

    stringstream ss_entries(listString); // Stream for comma-separated entries
    string entryStr;

    // 1. Loop through each individual comment entry (separated by comma)
    while (getline(ss_entries, entryStr, ',')) {
        if (entryStr.empty()) continue;

        stringstream ss_fields(entryStr); // Stream for hyphen-separated fields
        string field;
        vector<string> fields;

        // 2. Loop through the fields of a single comment (separated by hyphen '-')
        while (getline(ss_fields, field, '-')) {
            fields.push_back(field);
        }

        if (fields.size() < 4) {
            cerr << "Warning: Corrupted comment entry skipped." << endl;
            continue;
        }

        try {
            // 3. Extract and Reconstruct the Comment Object
            int commentID = stoi(fields[0]);
            int authorID = stoi(fields[1]);
            // NOTE: We do not need to parse the timestamp here since we didn't save it
            // in the simplified serializePost function, but we should fill it if we did.
            bool isDeleted = (fields[2] == "1"); // Convert 0/1 back to bool
            string content = decodeText(fields[3]);
            string timestamp = fields.size() >= 5 ? decodeText(fields[4]) : "";

            Comment comment(commentID, authorID, content, timestamp);
            comment.setDeleted(isDeleted);

            // 4. DSA Action: Insert the Comment into the DLL
            dll.insertAtEnd(comment); // Calls our custom DoublyLinkedList insertion logic

        } catch (const std::exception& e) {
            cerr << "Error reconstructing comment: " << e.what() << endl;
        }
    }
}

// ============================ LIKE DATA ========================================================

// Forward declaration for a helper function to populate the SetList
void parseLikeIDList(const string& listString, SetList<int>& sl);


/**
 * Loads all like relationships from likes.txt and returns a DoublyLinkedList of PostLikeEntry.
 * Each PostLikeEntry contains the Pos    erIDs who liked it.
 */
DoublyLinkedList<PostLikeEntry> DataLinkLayer::loadAllLikes() {
    DoublyLinkedList<PostLikeEntry> loadedLikes;
    std::ifstream inputFile(LIKES_FILE);
    std::string line;

    if (!inputFile.is_open()) {
        std::cerr << "Warning: Likes file not found or could not be opened. Starting with empty like data." << std::endl;
        return loadedLikes;
    }

    while (std::getline(inputFile, line)) {
        if (line.empty()) continue;

        try {
            size_t colonPos = line.find(':');
            if (colonPos == std::string::npos) {
                throw std::runtime_error("Missing colon delimiter.");
            }

            // Extract post ID
            int postID = std::stoi(line.substr(0, colonPos));

            // Extract user IDs after colon
            std::string userIDsStr = line.substr(colonPos + 1);

            // Create a PostLikeEntry
            PostLikeEntry entry(postID);
            SetList<int>& likedByUsers = entry.likedByUsers;

            // Safe parsing of comma-separated list
            std::stringstream ss(userIDsStr);
            std::string token;
            while (std::getline(ss, token, ',')) {
                // Trim whitespace
                token.erase(0, token.find_first_not_of(" \t\n\r"));
                token.erase(token.find_last_not_of(" \t\n\r") + 1);

                if (!token.empty()) {
                    likedByUsers.insert(std::stoi(token));
                }
            }

            loadedLikes.insertAtEnd(entry);
        }
        catch (const std::exception& e) {
            std::cerr << "Error deserializing like line: " << e.what()
            << ". Line skipped. Line content: " << line << std::endl;
        }
    }

    inputFile.close();
    return loadedLikes;
}


// --- Implementation of the Helper Parsing Function ---

/**
 * Helper function to parse a comma-separated string of IDs and insert them into a SetList.
 */
inline void parseLikeIDList(const string& listString, SetList<int>& sl) {
    if (listString.empty()) return;

    stringstream ss(listString);
    string token;

    while (getline(ss, token, ',')) {
        // Trim whitespace
        token.erase(0, token.find_first_not_of(" \t\n\r"));
        token.erase(token.find_last_not_of(" \t\n\r") + 1);

        if (!token.empty()) {
            try {
                int id = stoi(token);
                sl.insertUnique(id);
            } catch (const exception& e) {
                // Ignore invalid integers
                cerr << "Warning: invalid like ID '" << token << "' skipped." << endl;
            }
        }
    }
}




// ====================================== SAVE OPERATIONS =============================================
/**
 * Rewrites the entire users.txt file with the current state of all user objects.
 * This is used when a complex change (like adding/removing a friend) occurs.
 */
void DataLinkLayer::rewriteAllUsers(const vector<User>& users) {
    // ofstream opens the file for writing and automatically overwrites existing content.
    ofstream outputFile(USER_FILE);

    // 1. File Handling Check
    if (!outputFile.is_open()) {
        cerr << "Error: Could not open user file for writing: " << USER_FILE << endl;
        return;
    }

    // 2. Serialize and Write Loop
    for (const auto& user : users) {
        try {
            // A. Serialize the complex User object into a string
            string line = serializeUser(user);

            // B. Write the line and a newline character to the file
            outputFile << line << "\n";

        } catch (const exception& e) {
            cerr << "Error serializing user ID " << user.getUserID() << ": " << e.what() << ". Data may be lost." << endl;
        }
    }

    // 3. File Cleanup
    outputFile.close();
    cout << "Successfully rewrote " << users.size() << " user records to " << USER_FILE << endl;
}

/**
 * Rewrites the entire posts.txt file with the current state of the master post queue.
 * This function performs a safe, non-destructive traversal of the Circular Queue.
 */
void DataLinkLayer::rewriteAllPosts(const DSA_Queue<Post>& queue) {
    ofstream outputFile(POST_FILE);

    // 1. File Handling Check
    if (!outputFile.is_open()) {
        cerr << "Error: Could not open post file for writing: " << POST_FILE << endl;
        return;
    }

    // 2. Safe Traversal and Write Loop
    int current = queue.getFrontIndex(); // Start index

    // Iterate 'count' number of times, moving index circularly
    for (int i = 0; i < queue.getCount(); ++i) {
        try {
            // Get the Post object reference from the underlying array
            const Post& post = queue.getAt(current);

            // Serialize the Post
            string line = serializePost(post);

            // Write the line and a newline character
            outputFile << line << "\n";

            // Move to the next index using modulo arithmetic (Circular Logic)
            current = (current + 1) % MAX_QUEUE_SIZE;

        } catch (const exception& e) {
            cerr << "Error serializing post in queue: " << e.what() << ". Record skipped." << endl;
        }
    }

    // 3. File Cleanup
    outputFile.close();
    cout << "Successfully rewrote " << queue.getCount() << " post records to " << POST_FILE << endl;
}

/**
 * Rewrites the entire likes.txt file with the current state of all like relationships.
 * Format: PostID:UserID1,UserID2,UserID3... (one line per PostLikeEntry)
 */
void DataLinkLayer::rewriteAllLikes(const DoublyLinkedList<PostLikeEntry>& likeData) {
    ofstream outputFile(LIKES_FILE);

    // 1. File Handling Check
    if (!outputFile.is_open()) {
        cerr << "Error: Could not open likes file for writing: " << LIKES_FILE << endl;
        return;
    }

    // 2. Safe Traversal and Write Loop (Traversing the custom DLL)
    Node<PostLikeEntry>* currentEntry = likeData.getHead(); // Start of the DLL

    while (currentEntry != nullptr) {
        try {
            stringstream ss;
            const PostLikeEntry& entry = currentEntry->data;

            // A. Serialize the Post ID (Key)
            ss << entry.postID << ":";

            // B. Serialize the Liked-By User IDs (Value: Custom SetList)
            const SetList<int>& userIDs = entry.likedByUsers;
            SetNode<int>* currentUserIDNode = userIDs.getHead();
            bool firstID = true;

            // Traverse the internal SetList of User IDs
            while (currentUserIDNode != nullptr) {
                if (!firstID) {
                    ss << ","; // Comma separator for User IDs
                }
                ss << currentUserIDNode->data;
                currentUserIDNode = currentUserIDNode->next;
                firstID = false;
            }

            // C. Write the line and a newline character
            outputFile << ss.str() << "\n";

            // Move to the next index in the custom DLL
            currentEntry = currentEntry->next;

        } catch (const exception& e) {
            cerr << "Error serializing like entry for Post ID: " << currentEntry->data.postID << ". Record skipped." << endl;
            // Move to the next node even if this one failed
            currentEntry = currentEntry->next;
        }
    }

    // 3. File Cleanup
    outputFile.close();
    cout << "Successfully rewrote like records to " << LIKES_FILE << endl;
}
