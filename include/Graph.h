#pragma once
#include <iostream>
#include <string>
#include "Place.h"
#include "LinkedList.h"
using namespace std;

// The city map (an adjacency list).
//   places[id]  = the place with that id
//   roads[id]   = a linked list of roads leaving that place

class Graph {
public:
    Place* places;                // dynamic array of places
    LinkedList* roads;            // dynamic array of road lists
    int capacity;                 // how many places fit right now
    int placeCount;               // how many ids are used

    Graph() {
        capacity = 10;            // start small
        placeCount = 0;           // empty map
        places = new Place[capacity];
        roads = new LinkedList[capacity];
    }

    ~Graph() {                    // give the memory back
        delete[] places;
        delete[] roads;
    }

    // Make both arrays twice as big
    void grow() {
        int newCapacity = capacity * 2;
        Place* newPlaces = new Place[newCapacity];
        LinkedList* newRoads = new LinkedList[newCapacity];

        for (int i = 0; i < placeCount; i++) {
            newPlaces[i] = places[i];
            newRoads[i].head = roads[i].head;   // hand over the list
            roads[i].head = nullptr;            // so it is not deleted below
        }

        delete[] places;
        delete[] roads;
        places = newPlaces;
        roads = newRoads;
        capacity = newCapacity;
    }

    // ---------- PLACES ----------

    // Add a place with the next free id
    int addPlace(string name, string type) {
        int id = placeCount;
        if (addPlaceWithId(id, name, type)) {
            return id;
        }
        return -1;
    }

    // Add a place with a chosen id (for reading places.txt later)
    bool addPlaceWithId(int id, string name, string type) {
        if (id < placeCount) {
            return false;         // id already used
        }

        // Grow until this id fits
        while (id >= capacity) {
            grow();
        }

        // Skipped ids are marked as not active
        while (placeCount < id) {
            places[placeCount].id = placeCount;
            places[placeCount].active = false;
            placeCount++;
        }

        places[id].id = id;
        places[id].name = name;
        places[id].type = type;
        places[id].active = true;
        placeCount++;
        return true;
    }

    // Does this place exist?
    bool isValidPlace(int id) {
        if (id < 0 || id >= placeCount) {
            return false;
        }
        return places[id].active;
    }

    string getName(int id) {
        if (!isValidPlace(id)) {
            return "(unknown)";
        }
        return places[id].name;
    }

    // Delete a place and all its roads
    void removePlace(int id) {
        if (!isValidPlace(id)) {
            return;
        }
        removeAllRoadsOf(id);
        places[id].active = false;    // the id is never used again
    }

    int countActive() {
        int total = 0;
        for (int i = 0; i < placeCount; i++) {
            if (places[i].active) {
                total++;
            }
        }
        return total;
    }

    // ---------- ROADS ----------

    // Gives "" if the road is allowed, otherwise the reason
    string checkRoad(int a, int b, int distance) {
        if (!isValidPlace(a) || !isValidPlace(b)) {
            return "place does not exist";
        }
        if (a == b) {
            return "a road needs two different places";
        }
        if (distance <= 0) {
            return "distance must be more than zero";
        }
        if (hasRoad(a, b)) {
            return "road already exists";
        }
        return "";
    }

    // A road goes both ways, so we store it twice
    bool addRoad(int a, int b, int distance) {
        if (checkRoad(a, b, distance) != "") {
            return false;
        }
        roads[a].insert(b, distance);
        roads[b].insert(a, distance);
        return true;
    }

    bool removeRoad(int a, int b) {
        if (!hasRoad(a, b)) {
            return false;
        }
        roads[a].remove(b);
        roads[b].remove(a);
        return true;
    }

    bool hasRoad(int a, int b) {
        if (!isValidPlace(a) || !isValidPlace(b)) {
            return false;
        }
        return roads[a].contains(b);
    }

    // Length of the road, or -1 if there is no road
    int roadLength(int a, int b) {
        ListNode* current = firstRoadOf(a);
        while (current != nullptr) {
            if (current->data.to == b) {
                return current->data.distance;
            }
            current = current->next;
        }
        return -1;
    }

    void removeAllRoadsOf(int id) {
        if (!isValidPlace(id)) {
            return;
        }
        // Keep removing the first road until none are left
        while (roads[id].head != nullptr) {
            int neighbour = roads[id].head->data.to;
            removeRoad(id, neighbour);
        }
    }

    // First road of a place (BFS and DFS will use this)
    ListNode* firstRoadOf(int id) {
        if (!isValidPlace(id)) {
            return nullptr;
        }
        return roads[id].head;
    }

    int countRoads() {
        int total = 0;
        for (int i = 0; i < placeCount; i++) {
            ListNode* current = roads[i].head;
            while (current != nullptr) {
                total++;
                current = current->next;
            }
        }
        return total / 2;         // each road was counted twice
    }

    // Show the whole map
    void display() {
        for (int i = 0; i < placeCount; i++) {
            if (!places[i].active) {
                continue;
            }
            cout << i << " " << places[i].name << " -> ";
            ListNode* current = roads[i].head;
            while (current != nullptr) {
                cout << "(" << current->data.to << ", " << current->data.distance << "m) ";
                current = current->next;
            }
            cout << endl;
        }
    }


// VISUALIZE THE COMPLETE GRAPH
void visualizeGraph()
{
    cout << "\n";
    cout << "============================================\n";
    cout << "              GRAPH VISUALIZER              \n";
    cout << "============================================\n";

    cout << "Total Active Nodes: " << countActive() << endl;
    cout << "Total Roads: " << countRoads() << endl;

    cout << "--------------------------------------------\n";

    for (int i = 0; i < placeCount; i++)
    {
        if (!places[i].active)
            continue;

        cout << "\nNODE [" << i << "] "
             << places[i].name
             << " (" << places[i].type << ")\n";

        cout << "   |\n";

        ListNode* current = roads[i].head;

        if (current == nullptr)
        {
            cout << "   |---- No roads connected (Isolated Node)\n";
        }

        while (current != nullptr)
        {
            int neighbour = current->data.to;

            cout << "   |----> NODE [" << neighbour << "] "
                 << getName(neighbour)
                 << " (" << current->data.distance << "m)\n";

            current = current->next;
        }
    }

    cout << "\n============================================\n";
    cout << "             END OF GRAPH                  \n";
    cout << "============================================\n\n";
}

};