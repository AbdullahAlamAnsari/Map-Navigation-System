#include <iostream>
// Build from the Dsa folder: g++ -std=c++11 -Iinclude test/test_stage.cpp -o test_stage
#include "algorithm.h"
using namespace std;

int main() {
    Graph graph;
    graph.addPlace("Home", "house");      // 0
    graph.addPlace("Market", "market");   // 1
    graph.addPlace("Bank", "bank");       // 2
    graph.addPlace("Island", "park");     // 3 (no roads)

    graph.addRoad(0, 2, 900);             // direct but long
    graph.addRoad(0, 1, 200);
    graph.addRoad(1, 2, 300);

    Stack fewest;
    if (bfs(graph, 0, 2, fewest)) {
        cout << "Fewest stops: ";
        printRoute(graph, fewest);
    }

    Stack shortest;
    int distance = shortestRoute(graph, 0, 2, shortest);
    cout << "Shortest (" << distance << "m): ";
    printRoute(graph, shortest);

    cout << "Connected to Island? " << (isConnected(graph, 0, 3) ? "yes" : "no") << endl;
    cout << "Unreachable: ";
    listUnreachable(graph, 0);

    Facility f[3] = { {1, 500}, {2, 100}, {3, 300} };
    sortFacilities(f, 3);
    cout << "Sorted: " << f[0].distance << " " << f[1].distance << " " << f[2].distance << endl;
    cout << "Last within 350m: index " << lastWithinDistance(f, 0, 2, 350) << endl;

    graph.visualizeGraph();
}