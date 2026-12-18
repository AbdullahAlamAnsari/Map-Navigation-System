#pragma once

// A simple linked-list Queue.
// First value inserted is the first value removed.

struct QueueNode {
    int data;
    QueueNode* next;
};

class Queue {
private:
    QueueNode* front;
    QueueNode* rear;

public:
    Queue() {
        front = nullptr;
        rear = nullptr;
    }

    bool isEmpty() const {
        return front == nullptr;
    }

    void enqueue(int value) {
        QueueNode* node = new QueueNode;
        node->data = value;
        node->next = nullptr;

        if (isEmpty()) {
            front = node;
            rear = node;
        }
        else {
            rear->next = node;
            rear = node;
        }
    }

    int dequeue() {
        if (isEmpty()) {
            return -1;
        }

        QueueNode* temp = front;
        int value = temp->data;
        front = front->next;

        if (front == nullptr) {
            rear = nullptr;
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
