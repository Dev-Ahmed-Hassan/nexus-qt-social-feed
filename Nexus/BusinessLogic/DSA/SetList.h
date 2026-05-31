// BusinessLogic/DSA/SetList.h
#ifndef SETLIST_H
#define SETLIST_H

#include <iostream>
#include <type_traits>
#include <utility>
using namespace std;

template <typename T>
struct SetNode {
    T data;
    SetNode<T>* next;

    SetNode(const T& val) : data(val), next(nullptr) {}
};

template <typename T>
class SetList {
private:
    SetNode<T>* head;
    int count;

    void clear() {
        SetNode<T>* current = head;
        while (current) {
            SetNode<T>* nextNode = current->next;
            delete current;
            current = nextNode;
        }
        head = nullptr;
        count = 0;
    }

    void copyFrom(const SetList& other) {
        SetNode<T>* current = other.head;
        while (current) {
            insert(current->data);
            current = current->next;
        }
    }

public:
    SetList() : head(nullptr), count(0) {}
    SetList(const SetList& other) : SetList() {
        copyFrom(other);
    }
    SetList(SetList&& other) noexcept : SetList() {
        swap(other);
    }
    SetList& operator=(SetList other) {
        swap(other);
        return *this;
    }

    ~SetList() { clear(); }

    void swap(SetList& other) noexcept {
        std::swap(head, other.head);
        std::swap(count, other.count);
    }

    SetNode<T>* getHead() const { return head; }

    // --- DSA Methods ---

    bool contains(const T& value) const {
        SetNode<T>* current = head;
        while (current) {
            if constexpr (is_same_v<T, int>) {
                if (current->data == value) return true;
            } else {
                if (current->data.getID() == value.getID()) return true;
            }
            current = current->next;
        }
        return false;
    }

    // Insert at head, only if unique
    bool insertUnique(const T& value) {
        if (contains(value)) return false;

        SetNode<T>* newNode = new SetNode<T>(value);
        newNode->next = head;
        head = newNode;
        count++;
        return true;
    }

    // Insert at tail (safe, simple)
    bool insert(const T& value) {
        SetNode<T>* newNode = new SetNode<T>(value);
        if (!head) {
            head = newNode;
        } else {
            SetNode<T>* current = head;
            while (current->next) current = current->next;
            current->next = newNode;
        }
        count++;
        return true;
    }

    bool removeByID(int id) {
        SetNode<T>* current = head;
        SetNode<T>* previous = nullptr;

        while (current) {
            int currentID;
            if constexpr (is_same_v<T, int>) {
                currentID = current->data;
            } else {
                currentID = current->data.getID();
            }

            if (currentID == id) break;

            previous = current;
            current = current->next;
        }

        if (!current) return false;

        if (current == head) {
            head = current->next;
        } else {
            previous->next = current->next;
        }

        delete current;
        count--;
        return true;
    }

    int size() const { return count; }
    bool isEmpty() const { return count == 0; }
};

#endif // SETLIST_H
