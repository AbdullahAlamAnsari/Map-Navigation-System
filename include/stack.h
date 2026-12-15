#pragma once

// Stack: last in, first out (like a pile of plates).
//   top -> [3] -> [2] -> [1]

struct StackNode {
    int data;
    StackNode* next;
};

class Stack {
public:
    StackNode* top;

    Stack() {
        top = nullptr;
    }

    bool isEmpty() {
        return top == nullptr;
    }

    // Put a value on top
    void push(int value) {
        StackNode* node = new StackNode;
        node->data = value;
        node->next = top;
        top = node;
    }

    // Take the top value out. Gives -1 if empty.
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
