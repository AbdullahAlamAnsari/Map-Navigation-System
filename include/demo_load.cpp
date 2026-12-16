// Loads the dataset, then runs every algorithm from your algorithm.h.
// Build (from inside Dsa_Extras):
//   g++ -std=c++11 -I../Dsa/include -Iinclude demo_load.cpp -o demo
#include <iostream>
#include "algorithm.h"      // from ../Dsa/include
#include "DataLoader.h"
using namespace std;

int main() {
    Graph graph;
    LoadReport r = loadCampus(graph, "data/places.txt", "data/roads.txt");
    if (!r.ok) { cout << "Could not open data files (run from Dsa_Extras)\n"; return 1; }

    cout << "Loaded " << r.places << " places (" << r.inactive << " inactive), "
         << r.roads << " roads, " << r.skipped << " skipped\n\n";

    stack<int> fewest, shortest;
    bfs(graph, 0, 8, fewest);
    cout << "Fewest stops   : "; printRoute(graph, fewest);
    int meters = shortestRoute(graph, 0, 8, shortest);
    cout << "Shortest (" << meters << "m): "; printRoute(graph, shortest);

    cout << "\nMain Gate -> Staff Mosque connected? "
         << (isConnected(graph, 0, 19) ? "yes" : "no") << endl;
    cout << "Unreachable from Main Gate:\n"; listUnreachable(graph, 0);

    // Nearest hospitals from the Main Gate, sorted, then filtered by binary search
    int n = graph.placeCount;
    int* best = new int[n]; int* parent = new int[n];
    shortestAll(graph, 0, best, parent);
    Facility list[20]; int count = 0;
    for (int i = 0; i < n; i++)
        if (graph.isValidPlace(i) && graph.places[i].type == "hospital" && best[i] != INF)
            list[count++] = { i, best[i] };
    sortFacilities(list, count);
    cout << "\nHospitals by distance from Main Gate:\n";
    for (int i = 0; i < count; i++)
        cout << "  " << graph.getName(list[i].id) << " - " << list[i].distance << "m\n";
    cout << "Last within 1500m: index " << lastWithinDistance(list, 0, count - 1, 1500) << endl;

    delete[] best; delete[] parent;
    graph.visualizeGraph();
    return 0;
}
