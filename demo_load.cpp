// Loads the 200-place dataset and compares BFS with Dijkstra on real data.
// Build (from the Dsa folder, where places.txt and roads.txt live):
//   g++ -std=c++11 -Iinclude include/demo_load.cpp -o demo
//   ./demo                     (or: ./demo path/to/places.txt path/to/roads.txt)
#include <iostream>
#include "algorithm.h"
#include "DataLoader.h"
using namespace std;

// Total metres of a route (path is a copy, so the caller's stack is untouched)
int pathMeters(Graph &graph, stack<int> path) {
    int total = 0;
    int previous = path.top();
    path.pop();
    while (!path.empty()) {
        int current = path.top();
        path.pop();
        total += graph.roadLength(previous, current);
        previous = current;
    }
    return total;
}

int main(int argc, char *argv[]) {
    string placesFile = argc > 1 ? argv[1] : "places.txt";
    string roadsFile  = argc > 2 ? argv[2] : "roads.txt";

    Graph graph;
    LoadReport r = loadCampus(graph, placesFile, roadsFile);
    if (!r.ok) { cout << "Could not open data files. Run from the Dsa folder.\n"; return 1; }

    cout << "Loaded " << r.places << " places (" << r.inactive << " inactive), "
         << r.roads << " roads, " << r.skipped << " skipped line(s)\n\n";

    // ---- BFS vs Dijkstra from the Main Gate to every other place ----
    int source = 0, reachable = 0, differ = 0, shown = 0;
    for (int dest = 1; dest < graph.placeCount; dest++) {
        if (!graph.isValidPlace(dest)) continue;
        stack<int> fewest, shortest;
        if (!bfs(graph, source, dest, fewest)) continue;      // not reachable
        shortestRoute(graph, source, dest, shortest);
        reachable++;

        int bfsMeters = pathMeters(graph, fewest);
        int dijMeters = pathMeters(graph, shortest);
        if (bfsMeters != dijMeters) {
            differ++;
            if (shown < 3 && fewest.size() >= 4) {            // print a few examples
                shown++;
                cout << "Example to " << graph.getName(dest) << ":\n";
                cout << "  BFS      (" << fewest.size() - 1 << " roads, " << bfsMeters << "m): ";
                printRoute(graph, fewest);
                cout << "  Dijkstra (" << shortest.size() - 1 << " roads, " << dijMeters << "m): ";
                printRoute(graph, shortest);
                cout << endl;
            }
        }
    }
    cout << "From " << graph.getName(source) << ": " << reachable << " reachable places, "
         << "BFS and Dijkstra differ in metres for " << differ << " of them\n\n";

    cout << "Unreachable from " << graph.getName(source) << ":\n";
    listUnreachable(graph, source);

    // ---- Facilities: hostels sorted by distance (20+ items, so merge sort runs) ----
    int n = graph.placeCount;
    int *best = new int[n];
    int *parent = new int[n];
    Facility *list = new Facility[n];
    shortestAll(graph, source, best, parent);
    int count = 0;
    for (int i = 0; i < n; i++)
        if (graph.isValidPlace(i) && graph.places[i].type == "hostel" && best[i] != INF)
            list[count++] = { i, best[i] };
    sortFacilities(list, count);

    cout << "\nNearest hostels to " << graph.getName(source) << ":\n";
    for (int i = 0; i < count && i < 5; i++)
        cout << "  " << graph.getName(list[i].id) << " - " << list[i].distance << "m\n";
    int last = lastWithinDistance(list, 0, count - 1, 2500);
    cout << "Hostels within 2500m: " << last + 1 << " of " << count << endl;

    delete[] best; delete[] parent; delete[] list;
    return 0;
}
