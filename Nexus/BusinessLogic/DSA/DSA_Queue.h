// BusinessLogic/DSA/DSA_Queue.h
#ifndef DSA_QUEUE_H
#define DSA_QUEUE_H

#include <iostream>
#include <stdexcept> // Required for runtime_error
using namespace std;

// Fixed maximum capacity for the Queue.
const int MAX_QUEUE_SIZE = 1000;

template <typename T>
class DSA_Queue {
private:
    T data[MAX_QUEUE_SIZE]; // The fixed-size array holding the data (Posts)
    int front;              // Index of the first element (where dequeue happens)
    int rear;               // Index of the last element (where enqueue happens)
    int count;              // Number of items currently in the queue

public:
    // Constructor (Initializes indices for circular buffer)
    DSA_Queue() : front(0), rear(MAX_QUEUE_SIZE - 1), count(0) {
        // NOTE: The Post default constructor must exist to allow array initialization.
    }

    // --- Queue Methods (Declarations ONLY!) ---
    void enqueue(const T& item);
    T dequeue();
    T peek() const;

    // Status checks
    bool isFull() const { return count == MAX_QUEUE_SIZE; }
    bool isEmpty() const { return count == 0; }
    int size() const { return count; }

    // NOTE: We need public getters for the BLL/DAL to iterate without dequeuing.
    // Making these public for external BLL/DAL access (as seen in FeedManager.cpp):
    const T* getDataArray() const { return data; }
    int getFrontIndex() const { return front; }
    int getCount() const { return count; }
    const T& getAt(int index) const { return data[index]; }
    T& getAt(int index) { return data[index]; }

}; // <-- CLASS ENDS HERE!

// ------------------------------------------------------------------
// --- TEMPLATED FUNCTION DEFINITIONS (Must be OUTSIDE the class) ---
// ------------------------------------------------------------------

template <typename T>
void DSA_Queue<T>::enqueue(const T& item) {
    if (isFull()) {
        throw runtime_error("Queue is full. Cannot enqueue new posts.");
    }

    // Using Modulus for Circular Logic (Resues Space!)
    rear = (rear + 1) % MAX_QUEUE_SIZE;

    data[rear] = item;

    count++;
}

template <typename T>
T DSA_Queue<T>::dequeue() {
    if (isEmpty()) {
        throw runtime_error("Queue is empty. Cannot dequeue.");
    }

    // Retrieve the item at the front (the FIFO requirement)
    T item = data[front];

    // Calculate the new front index using modulo arithmetic (Circular Logic)
    front = (front + 1) % MAX_QUEUE_SIZE;

    count--;

    return item;
}

template <typename T>
T DSA_Queue<T>::peek() const {
    if (isEmpty()) {
        throw runtime_error("Queue is empty. Cannot peek.");
    }
    // Return the item at the front without modifying the indices
    return data[front];
}

#endif // DSA_QUEUE_H
