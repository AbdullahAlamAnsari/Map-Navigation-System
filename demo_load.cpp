// Demo using the pre-built campus dataset.
// Run the compile and run commands from the Dsa folder.

#include <iostream>
#include "include/algorithm.h"
#include "include/Data loader/DataLoader.h"

using namespace std;

// Prints a route and calculates its total distance.
// The Stack is consumed as it is printed.
int printRouteWithDistance(Graph& graph, Stack& path) {
    if (path.isEmpty()) {
        cout << "No route found." << endl;
        return INF;
    }

    int total = 0;
    int previous = path.pop();

    cout << graph.getName(previous);

    while (!path.isEmpty()) {
        int current = path.pop();
        int distance = graph.roadLength(previous, current);

        total += distance;
        cout << " -> " << graph.getName(current);

        previous = current;
    }

    cout << " (" << total << "m)" << endl;
    return total;
}

int main() {
    Graph graph;

    // Load the dataset from the Dsa folder.
    LoadReport report = loadCampus(graph, "places.txt", "roads.txt");

    if (!report.ok) {
        cout << "Could not open places.txt or roads.txt." << endl;
        cout << "Make sure CMD is currently inside the Dsa folder." << endl;
        return 1;
    }

    cout << "======================================" << endl;
    cout << "       CAMPUS NAVIGATION DEMO         " << endl;
    cout << "======================================" << endl;

    cout << "Places loaded : " << report.places << endl;
    cout << "Inactive      : " << report.inactive << endl;
    cout << "Roads loaded  : " << report.roads << endl;
    cout << "Skipped lines : " << report.skipped << endl;

    int source = 0;       // Main Gate
    int destination = 8;  // Lab 3

    cout << "\nRoute from " << graph.getName(source)
         << " to " << graph.getName(destination) << endl;

    Stack fewest;
    if (bfs(graph, source, destination, fewest)) {
        cout << "BFS (fewest roads): ";
        printRouteWithDistance(graph, fewest);
    } else {
        cout << "BFS: No route found." << endl;
    }

    Stack shortest;
    int shortestDistance = shortestRoute(graph, source, destination, shortest);

    cout << "Dijkstra (shortest distance): ";
    if (shortestDistance == INF) {
        cout << "No route found." << endl;
    } else {
        printRouteWithDistance(graph, shortest);
    }

    cout << "\nConnectivity check:" << endl;
    cout << graph.getName(source) << " -> " << graph.getName(19) << ": "
         << (isConnected(graph, source, 19) ? "Connected" : "Not connected")
         << endl;

    cout << "\nUnreachable places from Main Gate:" << endl;
    listUnreachable(graph, source);

    // Find and sort all reachable hospitals by distance from Main Gate.
    int n = graph.placeCount;
    int* best = new int[n];
    int* parent = new int[n];
    Facility* hospitals = new Facility[n];
    int count = 0;

    shortestAll(graph, source, best, parent);

    for (int i = 0; i < n; i++) {
        if (graph.isValidPlace(i) &&
            graph.places[i].type == "hospital" &&
            best[i] != INF) {
            hospitals[count].id = i;
            hospitals[count].distance = best[i];
            count++;
        }
    }

    sortFacilities(hospitals, count);

    cout << "\nHospitals sorted by distance from Main Gate:" << endl;
    for (int i = 0; i < count; i++) {
        cout << graph.getName(hospitals[i].id)
             << " - " << hospitals[i].distance << "m" << endl;
    }

    int last = lastWithinDistance(hospitals, 0, count - 1, 1500);
    cout << "Hospitals within 1500m: " << last + 1 << endl;

    delete[] best;
    delete[] parent;
    delete[] hospitals;

    cout << "\nDemo completed." << endl;
    return 0;
}
