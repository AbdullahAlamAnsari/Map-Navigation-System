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

    // Copying makes new nodes, so popping a copy does not change the original
    Stack(const Stack &other) {
        top = nullptr;
        copyFrom(other);
    }

    Stack& operator=(const Stack &other) {
        if (this != &other) {
            clear();
            copyFrom(other);
        }
        return *this;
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

    // Look at the top value without removing it. Gives -1 if empty.
    int peek() {
        if (isEmpty()) {
            return -1;
        }
        return top->data;
    }

    // How many values are on the stack
    int size() {
        int count = 0;
        for (StackNode* node = top; node != nullptr; node = node->next) {
            count++;
        }
        return count;
    }

    void clear() {
        while (!isEmpty()) {
            pop();
        }
    }

    ~Stack() {
        clear();
    }

private:
    // Copy the nodes of "other" in the same order (this stack must be empty)
    void copyFrom(const Stack &other) {
        StackNode* last = nullptr;
        for (StackNode* node = other.top; node != nullptr; node = node->next) {
            StackNode* copy = new StackNode;
            copy->data = node->data;
            copy->next = nullptr;
            if (last == nullptr) {
                top = copy;
            } else {
                last->next = copy;
            }
            last = copy;
        }
    }
};
