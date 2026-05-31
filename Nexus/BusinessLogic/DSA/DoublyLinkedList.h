// BusinessLogic/DSA/DoublyLinkedList.h
#ifndef DOUBLYLINKEDLIST_H
#define DOUBLYLINKEDLIST_H

#include <iostream>
#include <type_traits>
#include <utility>
using namespace std;

// Node Structure
template <typename T>
struct Node {
    T data;
    Node<T>* next; // Forward pointer
    Node<T>* prev; // Backward pointer

    Node(const T& val) : data(val), next(nullptr), prev(nullptr) {}
};

// 2.Doubly Linked List class (Declaration Only)
template <typename T>
class DoublyLinkedList {
private:
    Node<T>* head;
    Node<T>* tail;
    int count;

    void clear() {
        Node<T>* current = head;
        while (current != nullptr) {
            Node<T>* nextNode = current->next;
            delete current;
            current = nextNode;
        }
        head = nullptr;
        tail = nullptr;
        count = 0;
    }

    void copyFrom(const DoublyLinkedList& other) {
        Node<T>* current = other.head;
        while (current != nullptr) {
            insertAtEnd(current->data);
            current = current->next;
        }
    }

public:
    DoublyLinkedList() : head(nullptr), tail(nullptr), count(0) {}
    DoublyLinkedList(const DoublyLinkedList& other) : DoublyLinkedList() {
        copyFrom(other);
    }
    DoublyLinkedList(DoublyLinkedList&& other) noexcept : DoublyLinkedList() {
        swap(other);
    }
    DoublyLinkedList& operator=(DoublyLinkedList other) {
        swap(other);
        return *this;
    }

    ~DoublyLinkedList() { clear(); }

    void swap(DoublyLinkedList& other) noexcept {
        std::swap(head, other.head);
        std::swap(tail, other.tail);
        std::swap(count, other.count);
    }

    // --- Core DLL Methods (Declarations ONLY!) ---
    Node<T>* getHead() const { return head; }
    void insertAtEnd(const T& value);
    bool removeByID(int id);
    Node<T>* findByID(int id) const;

    // Getters
    int size() const { return count; }
    bool isEmpty() const { return count == 0; }
}; // <-- CLASS ENDS HERE!

// ------------------------------------------------------------------
// --- TEMPLATED FUNCTION DEFINITIONS (Must be OUTSIDE the class) ---
// ------------------------------------------------------------------



template <typename T>
void DoublyLinkedList<T>::insertAtEnd(const T& value) {
    Node<T>* newNode = new Node<T>(value);

    if (this->head == nullptr) { // Use 'this->' for clarity
        this->head = this->tail = newNode;
    } else {
        this->tail->next = newNode;
        newNode->prev = this->tail;
        this->tail = newNode;
    }
    this->count++;
}

template <typename T>
bool DoublyLinkedList<T>::removeByID(int id) {
    Node<T>* current = this->head;

    // --- 1. Search for the node ---
    while (current != nullptr) {

        // If T is int → compare directly
        if constexpr (std::is_same_v<T, int>) {
            if (current->data == id) {
                break;
            }
        }
        // If T is an object with getID()
        else {
            if (current->data.getID() == id) {
                break;
            }
        }

        current = current->next;
    }

    // --- 2. Node not found ---
    if (current == nullptr) {
        return false;
    }

    // --- 3. Remove the node ---

    // Not HEAD
    if (current->prev != nullptr) {
        current->prev->next = current->next;
    } else {
        this->head = current->next;
    }

    // Not TAIL
    if (current->next != nullptr) {
        current->next->prev = current->prev;
    } else {
        this->tail = current->prev;
    }

    // --- 4. Cleanup ---
    delete current;
    this->count--;

    return true;
}


template <typename T>
Node<T>* DoublyLinkedList<T>::findByID(int id) const {
    Node<T>* current = this->head;

    while (current != nullptr) {
        // --- FIX: Add conditional check for int vs. object ---
        // If T is int, compare data directly to id.
        if constexpr (std::is_same_v<T, int>) {
            if (current->data == id) {
                return current;
            }
        } else {
            // If T is an object (like Comment), use the getID() method.
            if (current->data.getID() == id) {
                return current;
            }
        }
        current = current->next;
    }
    return nullptr;
}

#endif // DOUBLYLINKEDLIST_H
