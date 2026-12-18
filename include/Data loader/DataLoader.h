#pragma once
// Loads the pre-built campus dataset into your existing Graph.
// Uses only Graph.h / Place.h from ../Dsa/include (nothing there is changed).
#include <fstream>
#include <iostream>
#include <cstdlib>
#include <sstream>
#include <string>
#include "../Graph.h"
using namespace std;

struct LoadReport {
    int places = 0;     // places added
    int inactive = 0;   // places added then deactivated
    int roads = 0;      // roads added
    int skipped = 0;    // lines rejected
    bool ok = false;    // false if a file could not be opened
};

// places.txt  ->  id|name|type|active|x|y   (x,y ignored here)
inline bool loadPlaces(Graph &graph, const string &path, LoadReport &report) {
    ifstream file(path.c_str());
    if (!file) return false;

    string line;
    while (getline(file, line)) {
        if (!line.empty() && line[line.size() - 1] == '\r') line.erase(line.size() - 1);
        if (line.empty() || line[0] == '#') continue;

        stringstream parts(line);
        string id, name, type, active;
        getline(parts, id, '|');
        getline(parts, name, '|');
        getline(parts, type, '|');
        getline(parts, active, '|');

        int placeId = atoi(id.c_str());
        if (!graph.addPlaceWithId(placeId, name, type)) {
            cout << "skipped place line: " << line << endl;
            report.skipped++;
            continue;
        }
        report.places++;
        if (active == "0") {            // keeps the id, but turns the place off
            graph.removePlace(placeId);
            report.inactive++;
        }
    }
    return true;
}

// roads.txt  ->  a b distance
inline bool loadRoads(Graph &graph, const string &path, LoadReport &report) {
    ifstream file(path.c_str());
    if (!file) return false;

    string line;
    while (getline(file, line)) {
        if (!line.empty() && line[line.size() - 1] == '\r') line.erase(line.size() - 1);
        if (line.empty() || line[0] == '#') continue;

        int a, b, distance;
        stringstream parts(line);
        if (!(parts >> a >> b >> distance)) { report.skipped++; continue; }

        string reason = graph.checkRoad(a, b, distance);   // "" means allowed
        if (reason != "") {
            cout << "skipped road " << a << "-" << b << ": " << reason << endl;
            report.skipped++;
            continue;
        }
        graph.addRoad(a, b, distance);
        report.roads++;
    }
    return true;
}

// One call: places first, then roads
inline LoadReport loadCampus(Graph &graph, const string &placesFile, const string &roadsFile) {
    LoadReport report;
    bool a = loadPlaces(graph, placesFile, report);
    bool b = loadRoads(graph, roadsFile, report);
    report.ok = a && b;
    return report;
}
