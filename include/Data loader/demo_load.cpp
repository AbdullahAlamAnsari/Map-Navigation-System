// Alternative demo entry point for the DataLoader.
// Compile and run this file from the Dsa folder.

#include <iostream>
#include "../algorithm.h"
#include "DataLoader.h"

using namespace std;

int main() {
    Graph graph;

    LoadReport report = loadCampus(graph, "places.txt", "roads.txt");

    if (!report.ok) {
        cout << "Could not open places.txt or roads.txt." << endl;
        cout << "Run this program from the Dsa folder." << endl;
        return 1;
    }

    cout << "Campus dataset loaded successfully." << endl;
    cout << "Places: " << report.places
         << " | Inactive: " << report.inactive
         << " | Roads: " << report.roads
         << " | Skipped: " << report.skipped << endl;

    cout << "\nMain Gate to Lab 3:" << endl;

    Stack route;
    if (bfs(graph, 0, 8, route)) {
        cout << "Fewest-stops route: ";
        printRoute(graph, route);
    }

    Stack shortest;
    int distance = shortestRoute(graph, 0, 8, shortest);

    if (distance != INF) {
        cout << "Shortest distance: " << distance << "m" << endl;
        cout << "Shortest route: ";
        printRoute(graph, shortest);
    } else {
        cout << "No route exists." << endl;
    }

    int* best = new int[graph.placeCount];
    int* parent = new int[graph.placeCount];

    shortestAll(graph, 0, best, parent);

    cout << "\nNearest reachable hospitals:" << endl;
    for (int i = 0; i < graph.placeCount; i++) {
        if (graph.isValidPlace(i) &&
            graph.places[i].type == "hospital" &&
            best[i] != INF) {
            cout << graph.getName(i) << " - " << best[i] << "m" << endl;
        }
    }

    delete[] best;
    delete[] parent;

    return 0;
}
