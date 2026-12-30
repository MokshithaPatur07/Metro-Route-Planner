#include "MetroSystem.h"

#include <cctype>
#include <limits>
#include <fstream>

namespace {

const size_t MAX_NAME_LENGTH = 60;

// Removes leading/trailing spaces and squeezes repeated spaces into one,
// so "  HITEC    City " becomes "HITEC City".
string cleanName(const string& name) {
    string result;
    bool pendingSpace = false;
    for (char ch : name) {
        if (isspace(static_cast<unsigned char>(ch))) {
            pendingSpace = !result.empty();
        } else {
            if (pendingSpace) result += ' ';
            pendingSpace = false;
            result += ch;
        }
    }
    return result;
}

// Lower-case form of a cleaned name, used as the lookup key.
string toKey(const string& name) {
    string key = cleanName(name);
    for (char& ch : key) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    return key;
}

// Key without spaces or punctuation, so "lakdikapul" can suggest "Lakdi-ka-pul".
string lettersAndDigits(const string& name) {
    string result;
    for (char ch : toKey(name)) {
        if (isalnum(static_cast<unsigned char>(ch))) result += ch;
    }
    return result;
}

} // namespace

constexpr double MetroSystem::MAX_DISTANCE_KM;

MetroSystem::MetroSystem() : totalRoutes(0) {}

// ============================================================
// Private Helpers
// ============================================================
int MetroSystem::getStationID(const string& name) const {
    auto it = stationIndex.find(toKey(name));
    if (it == stationIndex.end()) return -1;
    return it->second;
}

bool MetroSystem::hasStation(const string& name) const {
    return getStationID(name) != -1;
}

vector<int> MetroSystem::findPartialMatches(const string& text) const {
    vector<int> matches;
    string wanted = lettersAndDigits(text);
    if (wanted.empty()) return matches;

    for (int i = 0; i < (int)stations.size(); i++) {
        if (lettersAndDigits(stations[i]).find(wanted) != string::npos) {
            matches.push_back(i);
        }
    }
    return matches;
}

int MetroSystem::findStationOrReport(const string& name) const {
    int id = getStationID(name);
    if (id != -1) return id;

    cout << "[Error] Station \"" << cleanName(name) << "\" not found.\n";

    vector<int> matches = findPartialMatches(name);
    if (!matches.empty()) {
        cout << "        Did you mean:";
        // Show at most five suggestions
        for (int i = 0; i < (int)matches.size() && i < 5; i++) {
            cout << (i == 0 ? " " : ", ") << stations[matches[i]];
        }
        cout << "?\n";
    }
    return -1;
}

void MetroSystem::printDivider() const {
    cout << string(50, '-') << "\n";
}

// ============================================================
// 1. Add Station
// ============================================================
bool MetroSystem::addStation(const string& name, bool showMessage) {
    string displayName = cleanName(name);

    // Validate: empty or oversized name
    if (displayName.empty()) {
        cout << "[Error] Station name cannot be empty.\n";
        return false;
    }
    if (displayName.size() > MAX_NAME_LENGTH) {
        cout << "[Error] Station name is too long (maximum "
             << MAX_NAME_LENGTH << " characters).\n";
        return false;
    }
    // Validate: duplicate station (case-insensitive)
    int existing = getStationID(displayName);
    if (existing != -1) {
        cout << "[Error] Station \"" << stations[existing] << "\" already exists.\n";
        return false;
    }

    int id = (int)stations.size();
    stationIndex[toKey(displayName)] = id;
    stations.push_back(displayName);

    // Expand the adjacency list with an empty row for this station
    graph.push_back({});

    if (showMessage) {
        cout << "[Success] Station added: " << displayName
             << " (ID: " << id << ")\n";
    }
    return true;
}

// ============================================================
// 2. Add Route
// ============================================================
bool MetroSystem::addRoute(const string& source, const string& destination,
                           double distance, const string& line,
                           bool showMessage) {
    // Validate: stations exist
    int u = findStationOrReport(source);
    if (u == -1) return false;
    int v = findStationOrReport(destination);
    if (v == -1) return false;

    // Validate: self-loop
    if (u == v) {
        cout << "[Error] Source and destination cannot be the same station.\n";
        return false;
    }
    // Validate: distance. Dijkstra requires non-negative weights.
    if (!(distance > 0 && distance <= MAX_DISTANCE_KM)) {  // also rejects NaN
        cout << "[Error] Distance must be greater than 0 and at most "
             << MAX_DISTANCE_KM << " km.\n";
        return false;
    }
    // Validate: duplicate route
    for (const Edge& edge : graph[u]) {
        if (edge.to == v) {
            cout << "[Error] Route between \"" << stations[u]
                 << "\" and \"" << stations[v] << "\" already exists.\n";
            return false;
        }
    }

    // Add bidirectional edge
    graph[u].push_back({v, distance, line});
    graph[v].push_back({u, distance, line});
    totalRoutes++;

    if (showMessage) {
        cout << "[Success] Route added: " << stations[u]
             << " <-> " << stations[v]
             << " (" << distance << " km)\n";
    }
    return true;
}

// ============================================================
// 3. Display Metro Map
// ============================================================
void MetroSystem::displayMetroMap() const {
    if (stations.empty()) {
        cout << "[Info] No stations in the network yet.\n";
        return;
    }

    cout << "\n========== METRO MAP (Adjacency List) ==========\n";
    cout << "  Distances are sample estimates, not official data.\n\n";
    for (int i = 0; i < (int)stations.size(); i++) {
        cout << "  " << stations[i] << "\n";
        if (graph[i].empty()) {
            cout << "      (no connections)\n";
        }
        for (const Edge& edge : graph[i]) {
            cout << "      -> " << stations[edge.to] << " ("
                 << edge.distance << " km, " << edge.line << ")\n";
        }
    }
    cout << "=================================================\n";
}

// Export graph data for the local HTML/SVG map.
bool MetroSystem::exportVisualMapData(const string& fileName) const {
    ofstream out(fileName.c_str());
    if (!out) {
        cout << "[Error] Could not create " << fileName << ". Check folder permissions.\n";
        return false;
    }
    auto writeString = [&out](const string& value) {
        // Current station and line names contain no quote characters.
        out << '"' << value << '"';
    };
    out << "window.METRO_DATA = {stations:[";
    for (size_t i = 0; i < stations.size(); ++i) {
        if (i) out << ',';
        out << "{id:" << i << ",name:";
        writeString(stations[i]);
        out << ",interchange:" << (isInterchange(static_cast<int>(i)) ? "true" : "false") << "}";
    }
    out << "],edges:[";
    bool first = true;
    for (size_t u = 0; u < graph.size(); ++u) {
        for (const Edge& edge : graph[u]) {
            if (u >= static_cast<size_t>(edge.to)) continue;
            if (!first) out << ',';
            first = false;
            out << "{from:" << u << ",to:" << edge.to << ",distance:"
                << fixed << setprecision(2) << edge.distance << ",line:";
            writeString(edge.line);
            out << "}";
        }
    }
    out << "]};\n";
    cout << "[Success] Visual map data exported to " << fileName << ".\n";
    return true;
}

// ============================================================
// 4. Dijkstra's Shortest Path
// Time: O((V + E) log V) using a min-heap. Space: O(V + E).
// ============================================================
void MetroSystem::findShortestPath(const string& start, const string& end) const {
    // Validate inputs
    int source = findStationOrReport(start);
    if (source == -1) return;
    int dest = findStationOrReport(end);
    if (dest == -1) return;

    if (source == dest) {
        cout << "[Info] You are already at \"" << stations[source] << "\".\n";
        return;
    }

    int n = (int)stations.size();
    const double INF = numeric_limits<double>::infinity();

    // dist[i] = shortest distance found so far from source to station i
    vector<double> dist(n, INF);
    // parent[i] = previous station ID on that shortest path
    vector<int> parent(n, -1);
    // parentLine[i] = line used on the last step into station i
    vector<string> parentLine(n);

    // Min-heap of {distance, station ID}: the closest station is on top
    priority_queue<pair<double, int>, vector<pair<double, int>>,
                   greater<pair<double, int>>> pq;

    dist[source] = 0;
    pq.push({0, source});

    while (!pq.empty()) {
        double currDist = pq.top().first;
        int curr = pq.top().second;
        pq.pop();

        // The heap may hold old, longer entries for a station; skip them
        if (currDist > dist[curr]) continue;

        // Once the destination is popped, its distance cannot improve
        if (curr == dest) break;

        // Relaxation: is going through curr shorter than what we had?
        for (const Edge& edge : graph[curr]) {
            double candidate = dist[curr] + edge.distance;
            if (candidate < dist[edge.to]) {
                dist[edge.to] = candidate;
                parent[edge.to] = curr;
                parentLine[edge.to] = edge.line;
                pq.push({candidate, edge.to});
            }
        }
    }

    // No path found: the two stations are in different parts of the graph
    if (dist[dest] == INF) {
        cout << "[Info] No route available between \"" << stations[source]
             << "\" and \"" << stations[dest] << "\".\n";
        return;
    }

    // Walk back from destination to source using parent[], then reverse
    vector<int> path;
    for (int cur = dest; cur != -1; cur = parent[cur]) {
        path.push_back(cur);
    }
    reverse(path.begin(), path.end());

    // A walkway between two stations is not a train stop
    int walks = 0;
    for (int i = 1; i < (int)path.size(); i++) {
        if (parentLine[path[i]] == "Walk") walks++;
    }

    // Display results
    cout << "\n========== SHORTEST ROUTE ==========\n";
    cout << "  From    : " << stations[source] << "\n";
    cout << "  To      : " << stations[dest] << "\n";
    printDivider();
    for (int i = 0; i < (int)path.size(); i++) {
        cout << "  " << right << setw(3) << i + 1 << ". " << stations[path[i]];
        if (i > 0) cout << "  [" << parentLine[path[i]] << "]";
        cout << "\n";
    }
    printDivider();
    cout << "  Number of stops   : " << path.size() - 1 - walks << "\n";
    cout << "  Walking transfers : " << walks << "\n";
    cout << "  Total distance    : " << fixed << setprecision(1) << dist[dest]
         << " km (sample estimate)\n";
    cout.unsetf(ios::floatfield);
    cout << setprecision(6);
    cout << "=====================================\n";
}

// ============================================================
// 5. BFS Traversal
// Visits stations level by level using a queue. O(V + E).
// ============================================================
vector<int> MetroSystem::bfsOrder(int start) const {
    vector<bool> visited(stations.size(), false);
    vector<int> order;
    queue<int> bfsQueue;

    // Mark when pushing, so a station never enters the queue twice
    visited[start] = true;
    bfsQueue.push(start);

    while (!bfsQueue.empty()) {
        int curr = bfsQueue.front();
        bfsQueue.pop();
        order.push_back(curr);

        for (const Edge& edge : graph[curr]) {
            if (!visited[edge.to]) {
                visited[edge.to] = true;
                bfsQueue.push(edge.to);
            }
        }
    }
    return order;
}

// ============================================================
// 6. DFS Traversal (iterative, using a stack)
// Follows one branch as far as possible, then backtracks. O(V + E).
// ============================================================
vector<int> MetroSystem::dfsOrder(int start) const {
    vector<bool> visited(stations.size(), false);
    vector<int> order;
    stack<int> dfsStack;

    dfsStack.push(start);

    while (!dfsStack.empty()) {
        int curr = dfsStack.top();
        dfsStack.pop();

        // Mark when popping: this gives true depth-first order
        if (visited[curr]) continue;
        visited[curr] = true;
        order.push_back(curr);

        // Push neighbors in reverse so the first neighbor is explored first
        for (int i = (int)graph[curr].size() - 1; i >= 0; i--) {
            int neighbor = graph[curr][i].to;
            if (!visited[neighbor]) {
                dfsStack.push(neighbor);
            }
        }
    }
    return order;
}

void MetroSystem::printTraversal(const string& title,
                                 const vector<int>& order) const {
    cout << "\n========== " << title << " ==========\n";
    cout << "  Starting from: " << stations[order[0]] << "\n";
    cout << "  Order:\n";

    // Wrap long output so it stays readable in the console
    size_t width = 0;
    for (size_t i = 0; i < order.size(); i++) {
        string item = stations[order[i]];
        if (i + 1 < order.size()) item += " -->";

        if (width > 0 && width + item.size() > 72) {
            cout << "\n";
            width = 0;
        }
        cout << (width == 0 ? "  " : " ") << item;
        width += item.size() + 1;
    }

    cout << "\n  Total stations visited: " << order.size() << "\n";
    size_t unreached = stations.size() - order.size();
    if (unreached > 0) {
        cout << "  Not reachable from here: " << unreached << " station(s)\n";
    }
    cout << "====================================\n";
}

void MetroSystem::bfsTraversal(const string& startStation) const {
    int start = findStationOrReport(startStation);
    if (start == -1) return;
    printTraversal("BFS TRAVERSAL", bfsOrder(start));
}

void MetroSystem::dfsTraversal(const string& startStation) const {
    int start = findStationOrReport(startStation);
    if (start == -1) return;
    printTraversal("DFS TRAVERSAL", dfsOrder(start));
}

// ============================================================
// 7. Search Station
// Exact match first (ignoring case), then partial match.
// ============================================================
void MetroSystem::searchStation(const string& name) const {
    int id = getStationID(name);

    if (id == -1) {
        vector<int> matches = findPartialMatches(name);
        if (matches.empty()) {
            cout << "[Error] Station \"" << cleanName(name)
                 << "\" not found in the network.\n";
            return;
        }
        if (matches.size() > 1) {
            cout << "[Info] " << matches.size() << " stations match \""
                 << cleanName(name) << "\":\n";
            for (int match : matches) {
                cout << "    - " << stations[match] << "\n";
            }
            return;
        }
        id = matches[0];
    }

    cout << "\n========== STATION INFO ==========\n";
    cout << "  Name        : " << stations[id] << "\n";
    cout << "  Station ID  : " << id << "\n";
    cout << "  Connections : " << graph[id].size() << "\n";
    cout << "  Interchange : " << (isInterchange(id) ? "Yes" : "No") << "\n";

    if (!graph[id].empty()) {
        cout << "  Connected to:\n";
        for (const Edge& edge : graph[id]) {
            cout << "    -> " << stations[edge.to] << " (" << edge.distance
                 << " km, " << edge.line << ")\n";
        }
    }
    cout << "==================================\n";
}

// ============================================================
// 8. Network Statistics
// ============================================================
bool MetroSystem::isInterchange(int id) const {
    string firstLine;
    for (const Edge& edge : graph[id]) {
        if (edge.line == "Walk") return true;
        if (edge.line == "Custom") continue; // user routes have no line
        if (firstLine.empty()) firstLine = edge.line;
        else if (edge.line != firstLine) return true;
    }
    return false;
}

void MetroSystem::displayNetworkStats() const {
    cout << "\n========== NETWORK STATISTICS ==========\n";
    cout << "  Total Stations      : " << stations.size() << "\n";
    cout << "  Total Routes        : " << totalRoutes << "\n";

    if (stations.empty()) {
        cout << "=========================================\n";
        return;
    }

    int n = (int)stations.size();
    double totalLength = 0;
    size_t maxConnections = 0;
    int terminals = 0;
    int isolated = 0;
    vector<int> interchanges;

    for (int u = 0; u < n; u++) {
        maxConnections = max(maxConnections, graph[u].size());
        if (graph[u].size() == 1) terminals++;
        if (graph[u].empty()) isolated++;
        if (isInterchange(u)) interchanges.push_back(u);

        for (const Edge& edge : graph[u]) {
            // Each route is stored twice; count it once. Skip walkways.
            if (u < edge.to && edge.line != "Walk") totalLength += edge.distance;
        }
    }

    // Count connected components: run a traversal from every
    // station that no earlier traversal has reached.
    vector<bool> seen(n, false);
    vector<size_t> componentSizes;
    for (int u = 0; u < n; u++) {
        if (seen[u]) continue;
        vector<int> component = bfsOrder(u);
        for (int v : component) seen[v] = true;
        componentSizes.push_back(component.size());
    }
    sort(componentSizes.rbegin(), componentSizes.rend());

    cout << fixed << setprecision(1);
    cout << "  Total track length  : " << totalLength << " km (sample estimate)\n";
    cout << "  Average connections : " << 2.0 * totalRoutes / n << " per station\n";
    cout.unsetf(ios::floatfield);
    cout << setprecision(6);

    cout << "  Terminal stations   : " << terminals << "\n";
    cout << "  Isolated stations   : " << isolated << "\n";
    cout << "  Connected parts     : " << componentSizes.size() << " (sizes:";
    for (size_t size : componentSizes) cout << " " << size;
    cout << ")\n";

    cout << "  Network Hub         : ";
    bool first = true;
    for (int u = 0; u < n; u++) {
        if (graph[u].size() != maxConnections) continue;
        if (!first) cout << ", ";
        cout << stations[u];
        first = false;
    }
    cout << " (" << maxConnections << " connections)\n";

    cout << "  Interchanges        : " << interchanges.size() << "\n";
    for (int id : interchanges) cout << "      - " << stations[id] << "\n";
    cout << "=========================================\n";
}
