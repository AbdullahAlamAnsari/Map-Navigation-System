#include <iostream>
#include "D:\Dsa\include\algorithm.h"
using namespace std;

bool bfs(Graph& graph, int source, int destination, stack<int>& path)
{
    if (!graph.isValidPlace(source) ||
        !graph.isValidPlace(destination))
    {
        return false;
    }

    int n = graph.placeCount;
    cout<<n<<endl;

    bool* visited = new bool[n];
    int* parent = new int[n];

    // Initially, no place is visited
    for (int i = 0; i < n; i++)
    {
        visited[i] = false;
        parent[i] = -1;
    }

    queue<int> q;

    q.push(source);
    visited[source] = true;

    while (!q.empty())
    {
        int current = q.front();
        
        q.pop();

        ListNode* road = graph.firstRoadOf(current);

        while (road != nullptr)
        {
            int neighbour = road->data.to;

            if (visited[neighbour] == false)
            {
                visited[neighbour] = true;
                parent[neighbour] = current;

                q.push(neighbour);
            }

            road = road->next;
        }
    }


int main() {
    Graph graph;
    graph.addPlace("Home", "house");      // 0
    graph.addPlace("Market", "market");   // 1
    graph.addPlace("Bank", "bank");       // 2
    graph.addPlace("Island", "park");     // 3 (no roads)

    graph.addRoad(0, 2, 900);             // direct but long
    graph.addRoad(0, 1, 200);
    graph.addRoad(1, 2, 300);

    stack<int> fewest;
    if (bfs(graph, 0, 2, fewest)) {
        cout << "Fewest stops: ";
        printRoute(graph, fewest);
    }

    stack<int> shortest;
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