#ifndef METROSYSTEM_H
#define METROSYSTEM_H
#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <unordered_map>
#include <string>
#include <algorithm>
#include <iomanip>

using namespace std;

// One direction of a track (or walkway) in the adjacency list.
struct Edge {
    int to;          // ID of the neighbouring station
    double distance; // in km
    string line;     // e.g. "Line 1", "Walk" or "Custom"
};

// ============================================================
// MetroSystem Class
// Represents a metro network as an undirected, weighted graph
// stored in an adjacency list.
// Supports station management, route finding, and traversals.
// ============================================================
class MetroSystem {

private:
    // Maps normalized station name (lower case) -> integer ID.
    // This makes every lookup case-insensitive and O(1) on average.
    unordered_map<string, int> stationIndex;

    // Stores station names as they should be displayed (index = ID)
    vector<string> stations;

    // Adjacency list: graph[u] = all edges leaving station u
    vector<vector<Edge>> graph;

    // Tracks total number of routes (edges, undirected)
    int totalRoutes;

    // Helper: Get station ID; returns -1 if not found
    int getStationID(const string& name) const;

    // Helper: Get station ID, or print an error with suggestions
    int findStationOrReport(const string& name) const;

    // Helper: IDs of stations whose name contains the given text
    vector<int> findPartialMatches(const string& text) const;

    // Helper: Stations reachable from start, in BFS / DFS order
    vector<int> bfsOrder(int start) const;
    vector<int> dfsOrder(int start) const;

    // Helper: Print the result of a traversal
    void printTraversal(const string& title, const vector<int>& order) const;

    // Helper: True if passengers can change lines at this station
    bool isInterchange(int id) const;

    // Helper: Print a divider line for UI formatting
    void printDivider() const;

public:
    // Longest single route the program accepts (catches typing mistakes)
    static constexpr double MAX_DISTANCE_KM = 1000.0;

    // Constructor
    MetroSystem();

    // True if the station exists (ignores case and extra spaces)
    bool hasStation(const string& name) const;

    // 1. Add a new station. Returns false if the name is rejected.
    bool addStation(const string& name, bool showMessage = true);

    // 2. Add a bidirectional route. Returns false if rejected.
    bool addRoute(const string& source, const string& destination,
                  double distance, const string& line = "Custom",
                  bool showMessage = true);

    // 3. Display the full metro map as an adjacency list
    void displayMetroMap() const;

    // Export current graph data for the local HTML/SVG visual map.
    bool exportVisualMapData(const string& fileName = "metro-map-data.js") const;

    // 4. Find and display shortest path using Dijkstra's algorithm
    void findShortestPath(const string& start, const string& end) const;

    // 5. Breadth-First Search traversal from a station
    void bfsTraversal(const string& startStation) const;

    // 6. Depth-First Search traversal from a station
    void dfsTraversal(const string& startStation) const;

    // 7. Search for a station and show its connections
    void searchStation(const string& name) const;

    // 8. Display overall network statistics
    void displayNetworkStats() const;
};

#endif // METROSYSTEM_H
