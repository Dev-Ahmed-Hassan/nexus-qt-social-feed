// BusinessLogic/Models/Comment.h
#ifndef COMMENT_H
#define COMMENT_H

#include <string>
using namespace std;

class Comment {
private:
    int commentID;
    int authorID;
    string content;
    string timestamp;
    bool isDeleted;

public:
    // Constructor
    Comment(int id, int author, const string& cont, const string& ts)
        : commentID(id), authorID(author), content(cont), timestamp(ts), isDeleted(false) {}

    // Mutators
    void setContent(const string& newContent) { content = newContent; }
    void setDeleted(bool status) { isDeleted = status; }

    // Getters
    int getID() const { return commentID; }
    int getAuthorID() const { return authorID; }
    const string& getContent() const { return content; }
    bool getIsDeleted() const { return isDeleted; }
    const string& getTimestamp() const { return timestamp; }
};

#endif // COMMENT_H
