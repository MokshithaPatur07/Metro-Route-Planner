# Metro Route Planner

A C++17 graph-based metro navigation system that models a sample Hyderabad Metro network and finds shortest-distance routes between stations.

## Overview

Metro Route Planner helps users explore a metro network, search for stations, calculate shortest routes and understand station connectivity through graph traversal algorithms.

The project combines core Data Structures and Algorithms with a command-line interface and a browser-based visual metro map.

**Network:** Sample Hyderabad Metro Network  
**Language:** C++17  
**Graph Representation:** Weighted Adjacency List

## Features

- **Shortest Route:** Uses Dijkstra's algorithm to find the minimum-distance path between two stations.
- **BFS Traversal:** Explores the metro network using Breadth-First Search.
- **DFS Traversal:** Explores station connectivity using Depth-First Search.
- **Station Search:** Search for stations in the network.
- **Network Exploration:** View station connections and explore metro lines.
- **Dynamic Updates:** Add stations and routes.
- **Network Statistics:** View network information.
- **Visual Metro Map:** Export map data and view the network in a browser.

## Data Structures and Algorithms

| Concept | Application |
|---|---|
| Graph | Represents metro stations and connections |
| Weighted Adjacency List | Stores station-to-station connections and distances |
| Dijkstra's Algorithm | Minimum-distance route calculation |
| Breadth-First Search | Graph traversal |
| Depth-First Search | Graph traversal |
| Priority Queue | Efficient selection of the next minimum-distance station in Dijkstra's algorithm |

## Project Structure

```text
Metro-Route-Planner/
│
├── main.cpp
├── MetroSystem.cpp
├── MetroSystem.h
├── index.html
├── README.md
└── .vscode/
```

The program also generates `metro-map-data.js` when the visual map export option is selected.

## Requirements

- C++17 compatible compiler (GCC recommended)
- Ubuntu 24.04 / WSL 2, Linux or another supported C++ environment
- Web browser for viewing the visual metro map

## Installation and Execution

### 1. Clone the repository

```bash
git clone https://github.com/MokshithaPatur07/Metro-Route-Planner.git
cd Metro-Route-Planner
```

### 2. Install the compiler on Ubuntu

```bash
sudo apt update
sudo apt install g++ -y
```

### 3. Compile the project

```bash
g++ -std=c++17 -O2 -Wall -Wextra main.cpp MetroSystem.cpp -o metro
```

### 4. Run the application

```bash
./metro
```

## Application Menu

The application provides the following options:

1. Find Shortest Route
2. View All Connections
3. Open Visual Metro Map
4. Explore Metro Lines
5. BFS Traversal
6. DFS Traversal
7. Search Station
8. Add Station
9. Add Route
10. Network Statistics
0. Exit

## Example: Shortest Route

**Source:** Miyapur  
**Destination:** Ameerpet

Example output from a tested run:

```text
Miyapur
   |
JNTU College
   |
KPHB Colony
   |
Kukatpally
   |
Balanagar
   |
Moosapet
   |
Bharat Nagar
   |
Erragadda
   |
ESI Hospital
   |
SR Nagar
   |
Ameerpet

Number of stops: 10
Total distance: 11.7 km
```

The distances represent sample estimates used in this project and are not official Hyderabad Metro measurements.

## Visual Metro Map

Select option `3` from the application menu to export the visual map data.

Open `index.html` in a web browser to view the metro network.

## Limitations

- The Hyderabad network is a sample implementation, not an official or real-time metro network.
- Station distances are illustrative estimates.
- The application does not provide live train schedules, fares or real-time tracking.


## Author

**Karanam Patur Mokshitha**

GitHub: [MokshithaPatur07](https://github.com/MokshithaPatur07)