#pragma once
#include "Place.h"   // for Edge

// A linked list of roads.
//   head -> [to 3] -> [to 1] -> nullptr

struct ListNode {
    Edge data;        // one road
    ListNode* next;   // the next box
};

class LinkedList {
public:
    ListNode* head;

    LinkedList() {
        head = nullptr;               // empty at the start
    }

    // Add a road at the front
    void insert(int to, int distance) {
        ListNode* node = new ListNode;
        node->data.to = to;
        node->data.distance = distance;
        node->next = head;            // point to the old first box
        head = node;                  // new box is now first
    }

    // Remove the road that goes to "to"
    bool remove(int to) {
        ListNode* current = head;
        ListNode* previous = nullptr;

        while (current != nullptr) {
            if (current->data.to == to) {
                if (previous == nullptr) {
                    head = current->next;            // it was the first box
                } else {
                    previous->next = current->next;  // skip over it
                }
                delete current;
                return true;
            }
            previous = current;
            current = current->next;
        }
        return false;   // not found
    }

    // Is there a road to "to"?
    bool contains(int to) {
        ListNode* current = head;
        while (current != nullptr) {
            if (current->data.to == to) {
                return true;
            }
            current = current->next;
        }
        return false;
    }

    // Free the memory when the list is finished
    ~LinkedList() {
        while (head != nullptr) {
            ListNode* temp = head;
            head = head->next;
            delete temp;
        }
    }
};
