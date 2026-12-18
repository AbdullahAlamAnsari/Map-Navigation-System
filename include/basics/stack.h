#pragma once

// A simple linked-list Stack.
// The last value pushed is the first value popped.

struct StackNode {
    int data;
    StackNode* next;
};

class Stack {
private:
    StackNode* top;

public:
    Stack() {
        top = nullptr;
    }

    bool isEmpty() const {
        return top == nullptr;
    }

    void push(int value) {
        StackNode* node = new StackNode;
        node->data = value;
        node->next = top;
        top = node;
    }

    int pop() {
        if (isEmpty()) {
            return -1;
        }

        StackNode* temp = top;
        int value = temp->data;
        top = top->next;
        delete temp;

        return value;
    }

    ~Stack() {
        while (!isEmpty()) {
            pop();
        }
    }
};
