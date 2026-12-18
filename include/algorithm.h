#pragma once

#include <iostream>
#include "Graph.h"
#include "basics/stack.h"
#include "basics/queue.h"

using namespace std;

const int INF = 1000000000;

struct Facility {
    int id;
    int distance;
};

// =============================================================
// ROUTE RECONSTRUCTION
// =============================================================

void buildPath(int parent[], int destination, Stack& path) {
    int place = destination;

    while (place != -1) {
        path.push(place);
        place = parent[place];
    }
}

void printRoute(Graph& graph, Stack& path) {
    while (!path.isEmpty()) {
        cout << graph.getName(path.pop());

        if (!path.isEmpty()) {
            cout << " -> ";
        }
    }

    cout << endl;
}

// =============================================================
// BFS: FEWEST ROADS / STOPS
// =============================================================

bool bfs(Graph& graph, int source, int destination, Stack& path) {
    if (!graph.isValidPlace(source) ||
        !graph.isValidPlace(destination)) {
        return false;
    }

    int n = graph.placeCount;
    bool* visited = new bool[n]();
    int* parent = new int[n];

    for (int i = 0; i < n; i++) {
        parent[i] = -1;
    }

    Queue q;
    q.enqueue(source);
    visited[source] = true;

    while (!q.isEmpty()) {
        int place = q.dequeue();
        ListNode* road = graph.firstRoadOf(place);

        while (road != nullptr) {
            int neighbour = road->data.to;

            if (!visited[neighbour]) {
                visited[neighbour] = true;
                parent[neighbour] = place;
                q.enqueue(neighbour);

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
// ITERATIVE DFS: REACHABILITY
// =============================================================

void dfsIterative(Graph& graph, int start, bool visited[]) {
    if (!graph.isValidPlace(start)) {
        return;
    }

    Stack s;
    s.push(start);

    while (!s.isEmpty()) {
        int place = s.pop();

        if (!visited[place]) {
            visited[place] = true;
            ListNode* road = graph.firstRoadOf(place);

            while (road != nullptr) {
                int neighbour = road->data.to;

                if (!visited[neighbour]) {
                    s.push(neighbour);
                }

                road = road->next;
            }
        }
    }
}

bool isConnected(Graph& graph, int a, int b) {
    if (!graph.isValidPlace(a) || !graph.isValidPlace(b)) {
        return false;
    }

    bool* visited = new bool[graph.placeCount]();
    dfsIterative(graph, a, visited);

    bool answer = visited[b];
    delete[] visited;
    return answer;
}

void listUnreachable(Graph& graph, int start) {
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
// DIJKSTRA: SHORTEST DISTANCE TO ALL PLACES
// Uses a simple loop to find the smallest unvisited distance.
// No priority queue is used.
// =============================================================

void shortestAll(Graph& graph, int source, int best[], int parent[]) {
    int n = graph.placeCount;
    bool* visited = new bool[n]();

    for (int i = 0; i < n; i++) {
        best[i] = INF;
        parent[i] = -1;
    }

    if (!graph.isValidPlace(source)) {
        delete[] visited;
        return;
    }

    best[source] = 0;

    for (int i = 0; i < n; i++) {
        int smallest = INF;
        int place = -1;

        // Find the unvisited place with the smallest known distance.
        for (int j = 0; j < n; j++) {
            if (graph.isValidPlace(j) &&
                !visited[j] &&
                best[j] < smallest) {
                smallest = best[j];
                place = j;
            }
        }

        // No more reachable places.
        if (place == -1) {
            break;
        }

        visited[place] = true;

        // Check every road from the selected place.
        ListNode* road = graph.firstRoadOf(place);

        while (road != nullptr) {
            int neighbour = road->data.to;
            int newDistance = best[place] + road->data.distance;

            if (!visited[neighbour] &&
                newDistance < best[neighbour]) {
                best[neighbour] = newDistance;
                parent[neighbour] = place;
            }

            road = road->next;
        }
    }

    delete[] visited;
}

// Returns shortest distance, or INF if no route exists.
int shortestRoute(Graph& graph, int source, int destination, Stack& path) {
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

// =============================================================
// SORT FACILITIES BY DISTANCE
// =============================================================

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

void sortFacilities(Facility arr[], int n) {
    bubbleSort(arr, n);
}

// Finds the last index whose distance is <= maxDistance.
// The array must already be sorted in ascending distance order.
// Returns -1 if no facility is within the limit.
int lastWithinDistance(Facility arr[], int low, int high, int maxDistance) {
    if (low > high) {
        return high;
    }

    int middle = low + (high - low) / 2;

    if (arr[middle].distance <= maxDistance) {
        return lastWithinDistance(arr, middle + 1, high, maxDistance);
    }

    return lastWithinDistance(arr, low, middle - 1, maxDistance);
}
