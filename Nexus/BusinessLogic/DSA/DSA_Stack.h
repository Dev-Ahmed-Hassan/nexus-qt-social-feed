// BusinessLogic/DSA/DSA_Stack.h
#ifndef DSA_STACK_H
#define DSA_STACK_H

#include <iostream>
#include <stdexcept> // <--- ADDED: Required for runtime_error
using namespace std;

// We will adapt the Node struct concept for the Stack
template <typename T>
struct StackNode {
    T data;
    StackNode<T>* next; // Singly linked for simplicity and speed

    StackNode(const T& val) : data(val), next(nullptr) {}
};


template <typename T>
class DSA_Stack {
private:
    StackNode<T>* top; // CRITICAL: Only need a pointer to the top of the stack
    int count;

public:
    DSA_Stack() : top(nullptr), count(0) {}
    ~DSA_Stack() {
        while (top != nullptr) {
            StackNode<T>* current = top;
            top = top->next;
            delete current;
        }
        top = nullptr;
        count = 0;
    }

    // --- Core Stack Methods (LIFO Demonstration) ---
    void push(const T& item); // Adds item to the top (O(1))
    T pop();                   // Removes item from the top (O(1))
    T peek() const;            // Views item at the top

    bool isEmpty() const { return top == nullptr; }
}; // <-- CLASS ENDS HERE

// ------------------------------------------------------------------
// --- TEMPLATED FUNCTION DEFINITIONS (Must be OUTSIDE the class) ---
// ------------------------------------------------------------------

template <typename T> // <--- ADDED: Required for scope resolution
void DSA_Stack<T>::push(const T& item) {
    StackNode<T>* newNode = new StackNode<T>(item);

    // 1. New node points to the current top
    newNode->next = top;

    // 2. New node becomes the new top (LIFO)
    top = newNode;

    count++;
}

template <typename T> // <--- ADDED: Required for scope resolution
T DSA_Stack<T>::pop() {
    if (isEmpty()) {
        throw runtime_error("Stack is empty. Cannot pop.");
    }

    // 1. Get the data from the top node
    T poppedData = top->data;

    // 2. Move the top pointer down
    StackNode<T>* oldTop = top;
    top = top->next;

    // 3. Clean up memory
    delete oldTop; // EXPLICIT MEMORY CLEANUP
    count--;

    return poppedData;
}

template <typename T> // <--- ADDED: Required for scope resolution
T DSA_Stack<T>::peek() const {
    if (this->isEmpty()) {
        throw runtime_error("Stack is empty. Cannot peek.");
    }
    return this->top->data;
}

#endif // DSA_STACK_H
