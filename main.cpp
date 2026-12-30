#include "MetroSystem.h"

#include <cstdlib>
#include <sstream>
#include <limits>

void displayMenu() {
    cout << "\n====================================================\n";
    cout << "              METRO ROUTE PLANNER\n";
    cout << "             Hyderabad Metro Network\n";
    cout << "====================================================\n";
    cout << "  1. Find Shortest Route\n";
    cout << "  2. View All Connections (Text)\n";
    cout << "  3. Open Visual Metro Map\n";
    cout << "  4. Explore Metro Lines (see README for line order)\n";
    cout << "  5. BFS Traversal\n";
    cout << "  6. DFS Traversal\n";
    cout << "  7. Search Station\n";
    cout << "  8. Add Station\n";
    cout << "  9. Add Route\n";
    cout << " 10. Network Statistics\n";
    cout << "  0. Exit\n";
    cout << "----------------------------------------------------\n";
    cout << "  Enter choice: ";
}

string getInput(const string& prompt) {
    string input;
    cout << prompt;
    if (!getline(cin, input)) {
        cout << "\nInput closed. Goodbye!\n";
        exit(0);
    }
    return input;
}

template <typename Number>
bool parseNumber(const string& text, Number& value) {
    istringstream stream(text);
    char extra;
    return (stream >> value) && !(stream >> extra);
}

struct LineStop { const char* name; double kmFromPrevious; };

void addLine(MetroSystem& metro, const string& line, const vector<LineStop>& stops) {
    for (size_t i = 0; i < stops.size(); ++i) {
        if (!metro.hasStation(stops[i].name)) metro.addStation(stops[i].name, false);
        if (i > 0) metro.addRoute(stops[i - 1].name, stops[i].name,
                                  stops[i].kmFromPrevious, line, false);
    }
}

void loadSampleNetwork(MetroSystem& metro) {
    addLine(metro, "Red Line", {
        {"Miyapur",0},{"JNTU College",1.8},{"KPHB Colony",1.2},{"Kukatpally",1.5},
        {"Balanagar",1.3},{"Moosapet",0.9},{"Bharat Nagar",1.0},{"Erragadda",1.1},
        {"ESI Hospital",0.9},{"SR Nagar",1.0},{"Ameerpet",1.0},{"Punjagutta",1.0},
        {"Irrum Manzil",0.9},{"Khairatabad",1.1},{"Lakdi-ka-pul",1.2},{"Assembly",1.0},
        {"Nampally",1.0},{"Gandhi Bhavan",0.8},{"Osmania Medical College",0.9},
        {"MGBS",1.0},{"Malakpet",1.4},{"New Market",1.0},{"Musarambagh",1.1},
        {"Dilsukhnagar",1.3},{"Chaitanyapuri",0.9},{"Victoria Memorial",1.2},{"LB Nagar",1.3}
    });
    addLine(metro, "Blue Line", {
        {"Nagole",0},{"Uppal",1.0},{"Stadium",1.0},{"NGRI",1.0},{"Habsiguda",1.2},
        {"Tarnaka",1.5},{"Mettuguda",1.6},{"Secunderabad East",1.3},{"Parade Ground",1.6},
        {"Paradise",1.1},{"Rasoolpura",1.0},{"Prakash Nagar",1.1},{"Begumpet",1.2},
        {"Ameerpet",1.5},{"Madhura Nagar",1.2},{"Yusufguda",1.1},
        {"Road No 5 Jubilee Hills",1.2},{"Jubilee Hills Check Post",0.9},
        {"Peddamma Gudi",1.0},{"Madhapur",1.1},{"Durgam Cheruvu",1.0},
        {"HITEC City",1.4},{"Raidurg",1.5}
    });
    addLine(metro, "Green Line", {
        {"JBS Parade Ground",0},{"Secunderabad West",1.1},{"Gandhi Hospital",1.3},
        {"Musheerabad",1.2},{"RTC X Roads",1.4},{"Chikkadpally",1.0},
        {"Narayanguda",1.1},{"Sultan Bazaar",1.3},{"MGBS",1.4}
    });
    metro.addRoute("Parade Ground", "JBS Parade Ground", 0.3, "Walk", false);
}

void pauseForMenu() {
    cout << "\nPress Enter to return to the main menu...";
    string ignored;
    getline(cin, ignored);
}

int main() {
    MetroSystem metro;
    loadSampleNetwork(metro);
    cout << "\nWelcome to Metro Route Planner.\n";
    cout << "Sample Hyderabad network loaded (distances are estimates).\n";

    while (true) {
        displayMenu();
        int choice = -1;
        if (!parseNumber(getInput(""), choice)) {
            cout << "[Error] Please enter a valid menu number.\n";
            continue;
        }
        if (choice == 0) {
            cout << "\nThank you for using Metro Route Planner. Goodbye!\n";
            break;
        }
        switch (choice) {
            case 1: {
                string src = getInput("Starting station: ");
                string dest = getInput("Destination station: ");
                metro.findShortestPath(src, dest);
                break;
            }
            case 2:
                metro.displayMetroMap();
                break;
            case 3: {
                if (metro.exportVisualMapData()) {
#ifdef _WIN32
                    const int result = system("start \"\" \"index.html\"");
                    if (result != 0) cout << "Open index.html manually from this project folder.\n";
#else
                    cout << "Open index.html in your web browser to view the map.\n";
#endif
                }
                break;
            }
            case 4:
                cout << "\nMetro lines are shown in the visual map. Choose option 3 to explore them.\n";
                break;
            case 5:
                metro.bfsTraversal(getInput("Starting station for BFS: "));
                break;
            case 6:
                metro.dfsTraversal(getInput("Starting station for DFS: "));
                break;
            case 7:
                metro.searchStation(getInput("Station name to search: "));
                break;
            case 8:
                metro.addStation(getInput("New station name: "));
                break;
            case 9: {
                string src = getInput("Source station: ");
                string dest = getInput("Destination station: ");
                double distance = 0;
                if (!parseNumber(getInput("Distance in km: "), distance))
                    cout << "[Error] Enter a valid numeric distance.\n";
                else
                    metro.addRoute(src, dest, distance);
                break;
            }
            case 10:
                metro.displayNetworkStats();
                break;
            default:
                cout << "[Error] Choose a number from 0 to 10.\n";
        }
        if (choice >= 1 && choice <= 10) pauseForMenu();
    }
    return 0;
}
