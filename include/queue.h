#pragma once

// Queue: first in, first out (like a line at a shop).
//   front -> [1] -> [2] -> [3] <- rear

struct QueueNode {
    int data;
    QueueNode* next;
};

class Queue {
public:
    QueueNode* front;
    QueueNode* rear;

    Queue() {
        front = nullptr;
        rear = nullptr;
    }

    bool isEmpty() {
        return front == nullptr;
    }

    // Join at the back
    void enqueue(int value) {
        QueueNode* node = new QueueNode;
        node->data = value;
        node->next = nullptr;

        if (isEmpty()) {
            front = node;
            rear = node;
        } else {
            rear->next = node;
            rear = node;
        }
    }

    // Leave from the front. Gives -1 if empty.
    int dequeue() {
        if (isEmpty()) {
            return -1;
        }
        QueueNode* temp = front;
        int value = temp->data;
        front = front->next;
        if (front == nullptr) {
            rear = nullptr;       // the queue is now empty
        }
        delete temp;
        return value;
    }

    ~Queue() {
        while (!isEmpty()) {
            dequeue();
        }
    }
};
