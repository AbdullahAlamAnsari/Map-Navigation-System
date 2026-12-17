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

    // A queue is never copied (a copy would share and delete the same nodes)
    Queue(const Queue &) = delete;
    Queue& operator=(const Queue &) = delete;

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

// Priority queue (min-heap) used by Dijkstra.
// The entry with the smallest distance always comes out first.
// It is a binary tree stored in an array:
//   parent of i = (i - 1) / 2,   children of i = 2i + 1 and 2i + 2

struct HeapItem {
    int distance;
    int place;
};

class PriorityQueue {
public:
    HeapItem* items;
    int capacity;
    int count;

    PriorityQueue() {
        capacity = 16;
        count = 0;
        items = new HeapItem[capacity];
    }

    ~PriorityQueue() {
        delete[] items;
    }

    PriorityQueue(const PriorityQueue &) = delete;
    PriorityQueue& operator=(const PriorityQueue &) = delete;

    bool isEmpty() {
        return count == 0;
    }

    // Add at the end, then move it up while it is smaller than its parent
    void enqueue(int distance, int place) {
        if (count == capacity) {
            grow();
        }
        int i = count;
        items[i].distance = distance;
        items[i].place = place;
        count++;

        while (i > 0 && isSmaller(items[i], items[(i - 1) / 2])) {
            swapItems(i, (i - 1) / 2);
            i = (i - 1) / 2;
        }
    }

    // Remove the smallest entry. Gives {-1, -1} if empty.
    HeapItem dequeue() {
        if (isEmpty()) {
            HeapItem none = { -1, -1 };
            return none;
        }
        HeapItem smallest = items[0];
        count--;
        items[0] = items[count];     // last entry goes to the top

        int i = 0;
        while (true) {               // move it down to its place
            int left = 2 * i + 1;
            int right = left + 1;
            int best = i;
            if (left < count && isSmaller(items[left], items[best])) best = left;
            if (right < count && isSmaller(items[right], items[best])) best = right;
            if (best == i) break;
            swapItems(i, best);
            i = best;
        }
        return smallest;
    }

private:
    // Smaller distance first; on a tie, smaller place id first
    bool isSmaller(HeapItem a, HeapItem b) {
        if (a.distance != b.distance) {
            return a.distance < b.distance;
        }
        return a.place < b.place;
    }

    void swapItems(int a, int b) {
        HeapItem temp = items[a];
        items[a] = items[b];
        items[b] = temp;
    }

    void grow() {
        HeapItem* bigger = new HeapItem[capacity * 2];
        for (int i = 0; i < count; i++) {
            bigger[i] = items[i];
        }
        delete[] items;
        items = bigger;
        capacity = capacity * 2;
    }
};
