#pragma once
#include <iostream>
#include <queue>
#include <stack>
#include "Graph.h"
#include <climits>
using namespace std;

const int INF = 1000000000;   // "infinity": means not reached yet

struct Facility {             // used for "nearest hospital" etc.
    int id;
    int distance;
};

// =============================================================
// ROUTES
// =============================================================

// parent[x] = the place we came from to reach x (-1 at the start).
// We walk backwards and push on a stack, so popping gives
// the route in the correct order.
void buildPath(int parent[], int destination, stack<int> &path) {
    int place = destination;
    while (place != -1) {
        path.push(place);
        place = parent[place];
    }
}

// Note: "path" is a copy here, so popping does not change the original
void printRoute(Graph &graph, stack<int> path) {
    while (!path.empty()) {
        cout << graph.getName(path.top());
        path.pop();
        if (!path.empty()) {
            cout << " -> ";
        }
    }
    cout << endl;
}

// ---------- BFS: the route with the FEWEST STOPS ----------
bool bfs(Graph &graph, int source, int destination, stack<int> &path) {
    if (!graph.isValidPlace(source) || !graph.isValidPlace(destination)) {
        return false;
    }

    int n = graph.placeCount;
    bool* visited = new bool[n];
    int* parent = new int[n];
    for (int i = 0; i < n; i++) {
        visited[i] = false;
        parent[i] = -1;
    }

    queue<int> q;
    q.push(source);
    visited[source] = true;

    while (!q.empty()) {
        int place = q.front();
        q.pop();

        ListNode* road = graph.firstRoadOf(place);
        while (road != nullptr) {
            int neighbour = road->data.to;
            if (!visited[neighbour]) {
                visited[neighbour] = true;
                parent[neighbour] = place;
                q.push(neighbour);

                 if (neighbour == destination) {
                 buildPath(parent, destination, path);
                 delete[] visited;
                 delete[] parent;
                 return true;
                }
            }
            road = road->next;
        }
    }

    bool found = visited[destination];
    if (found) {
        buildPath(parent, destination, path);
    }

    delete[] visited;
    delete[] parent;
    return found;
}

// =============================================================
// DFS: which places can we reach?
// =============================================================

// Version 1: the function calls itself
void dfsRecursive(Graph &graph, int place, bool visited[]) {
    visited[place] = true;

    ListNode* road = graph.firstRoadOf(place);
    while (road != nullptr) {
        if (!visited[road->data.to]) {
            dfsRecursive(graph, road->data.to, visited);
        }
        road = road->next;
    }
}

// Version 2: we use a stack instead
void dfsIterative(Graph &graph, int start, bool visited[]) {
    stack<int> s;
    s.push(start);

    while (!s.empty()) {
        int place = s.top();
        s.pop();

        if (!visited[place]) {
            visited[place] = true;

            ListNode* road = graph.firstRoadOf(place);
            while (road != nullptr) {
                if (!visited[road->data.to]) {
                    s.push(road->data.to);
                }
                road = road->next;
            }
        }
    }
}

// Can we get from a to b?
bool isConnected(Graph &graph, int a, int b) {
    if (!graph.isValidPlace(a) || !graph.isValidPlace(b)) {
        return false;
    }

    bool* visited = new bool[graph.placeCount]();   // () sets all to false
    dfsRecursive(graph, a, visited);
    bool answer = visited[b];

    delete[] visited;
    return answer;
}

// Print every place we cannot reach from "start"
void listUnreachable(Graph &graph, int start) {
    if (!graph.isValidPlace(start)) {
        return;
    }

    bool* visited = new bool[graph.placeCount]();
    dfsIterative(graph, start, visited);

    for (int i = 0; i < graph.placeCount; i++) {
        if (graph.isValidPlace(i) && !visited[i]) {
            cout << graph.getName(i) << endl;
        }
    }

    delete[] visited;
}

// =============================================================
// SHORTEST DISTANCE (backtracking)
// =============================================================


// =============================================================
// SHORTEST DISTANCE (DIJKSTRA'S ALGORITHM)
// =============================================================

// Find shortest distances from source to all other places
void shortestAll(Graph &graph, int source, int best[], int parent[]) {

    // Step 1: Initialize arrays
    for (int i = 0; i < graph.placeCount; i++) {
        best[i] = INF;
        parent[i] = -1;
    }

    if (!graph.isValidPlace(source)) return;

    // Step 2: Min-heap
    // Stores {distance, place ID}
    priority_queue<
        pair<int, int>,
        vector<pair<int, int>>,
        greater<pair<int, int>>
    > pq;

    best[source] = 0;
    pq.push({0, source});

    // Step 3: Process places
    while (!pq.empty()) {

        int currentDistance = pq.top().first;
        int place = pq.top().second;
        pq.pop();

        // Ignore outdated entries
        if (currentDistance > best[place]) {
            continue;
        }

        // Step 4: Explore neighbouring roads
        ListNode* road = graph.firstRoadOf(place);

        while (road != nullptr) {

            int neighbour = road->data.to;
            int newDistance = currentDistance + road->data.distance;

            // Step 5: Relaxation
            if (newDistance < best[neighbour]) {

                best[neighbour] = newDistance;
                parent[neighbour] = place;

                pq.push({newDistance, neighbour});
            }

            road = road->next;
        }
    }
}

// Find shortest route between two places
int shortestRoute(Graph &graph, int source, int destination, stack<int> &path) {

    if (!graph.isValidPlace(source) ||
        !graph.isValidPlace(destination)) {
        return INF;
    }

    int* best = new int[graph.placeCount];
    int* parent = new int[graph.placeCount];

    shortestAll(graph, source, best, parent);

    int answer = best[destination];

    if (answer != INF) {
        buildPath(parent, destination, path);
    }

    delete[] best;
    delete[] parent;

    return answer;
}

// Gives the total distance, or INF if there is no route
int shortestRoute_dis(Graph &graph, int source, int destination, stack<int> &path) {
    if (!graph.isValidPlace(source) || !graph.isValidPlace(destination)) {
        return INF;
    }

    int* best = new int[graph.placeCount];
    int* parent = new int[graph.placeCount];
    shortestAll(graph, source, best, parent);

    int answer = best[destination];
    if (answer != INF) {
        buildPath(parent, destination, path);
    }

    delete[] best;
    delete[] parent;
    return answer;
}

// =============================================================
// SORTING (by distance)
// =============================================================

// Join two sorted halves: left..middle and middle+1..right
void mergeHalves(Facility arr[], int left, int middle, int right) {
    Facility* temp = new Facility[right - left + 1];
    int i = left;          // left half
    int j = middle + 1;    // right half
    int k = 0;             // temp

    while (i <= middle && j <= right) {
        if (arr[i].distance <= arr[j].distance) {
            temp[k] = arr[i];
            i++;
        } else {
            temp[k] = arr[j];
            j++;
        }
        k++;
    }
    while (i <= middle) {      // left-overs
        temp[k] = arr[i];
        i++;
        k++;
    }
    while (j <= right) {
        temp[k] = arr[j];
        j++;
        k++;
    }

    for (int x = 0; x < k; x++) {
        arr[left + x] = temp[x];
    }
    delete[] temp;
}

void mergeSort(Facility arr[], int left, int right) {
    if (left >= right) {
        return;                // 0 or 1 item is already sorted
    }
    int middle = (left + right) / 2;
    mergeSort(arr, left, middle);
    mergeSort(arr, middle + 1, right);
    mergeHalves(arr, left, middle, right);
}

void insertionSort(Facility arr[], int n) {
    for (int i = 1; i < n; i++) {
        Facility item = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j].distance > item.distance) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = item;
    }
}

void bubbleSort(Facility arr[], int n) {
    for (int pass = 0; pass < n - 1; pass++) {
        for (int i = 0; i < n - 1 - pass; i++) {
            if (arr[i].distance > arr[i + 1].distance) {
                Facility temp = arr[i];
                arr[i] = arr[i + 1];
                arr[i + 1] = temp;
            }
        }
    }
}

// Small list: insertion sort. Big list: merge sort.
void sortFacilities(Facility arr[], int n) {
    if (n <= 10) {
        insertionSort(arr, n);
    } else {
        mergeSort(arr, 0, n - 1);
    }
}

// =============================================================
// BINARY SEARCH (on a sorted array)
// Gives the index of the LAST facility within maxDistance, or -1
// =============================================================
int lastWithinDistance(Facility arr[], int low, int high, int maxDistance) {
    if (low > high) {
        return high;
    }
    int middle = (low + high) / 2;
    if (arr[middle].distance <= maxDistance) {
        return lastWithinDistance(arr, middle + 1, high, maxDistance);   // go right
    }
    return lastWithinDistance(arr, low, middle - 1, maxDistance);        // go left
}
