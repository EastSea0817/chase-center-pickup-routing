// distance_table.cpp
// Builds the exit -> pickup walking distance table with our heap Dijkstra.
//
// Steps:
//   1. Load the walking graph (adjacency list).
//   2. Read points.csv and snap every exit / pickup point to its nearest vertex.
//   3. Run dijkstraHeap once from each exit (one run gives distances to ALL vertices,
//      so 2 exits = 2 runs, no matter how many pickup points there are).
//   4. Read off dist[pickup vertex] for every pickup point and print/save the table.
//
// Usage: ./distance_table nodes_2000m.csv edges_2000m.csv points.csv [distance_table.csv]
#include <chrono>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <vector>

#include "dijkstra.h"
#include "graph.h"
#include "points.h"

// Straight-line distance in meters between two lat/lon points (fine for short distances).
static double straightMeters(double lat1, double lon1, double lat2, double lon2) {
    const double PI = 3.14159265358979323846;
    double x = (lon2 - lon1) * 111320.0 * std::cos(lat1 * PI / 180.0);
    double y = (lat2 - lat1) * 110540.0;
    return std::sqrt(x * x + y * y);
}

int main(int argc, char* argv[]) {
    if (argc < 4) {
        std::cerr << "Usage: " << argv[0]
                  << " nodes.csv edges.csv points.csv [distance_table.csv]\n";
        return 1;
    }
    std::string outFile = argc >= 5 ? argv[4] : "distance_table.csv";

    // 1. Graph
    Graph g;
    if (!g.loadFromCSV(argv[1], argv[2])) return 1;
    std::cout << "Graph: " << g.numVertices() << " vertices, " << g.numEdges() << " edges\n\n";

    // 2. Points, snapped to the nearest vertex
    std::vector<Point> exits, pickups;
    if (!readPoints(argv[3], exits, pickups)) return 1;
    std::cout << std::fixed << std::setprecision(1);
    std::cout << "Snapping points to the nearest intersection:\n";
    for (std::vector<Point>* list : {&exits, &pickups}) {
        for (Point& p : *list) {
            p.vertex = g.nearestVertex(p.lat, p.lon);
            double away = straightMeters(p.lat, p.lon, g.node(p.vertex).lat, g.node(p.vertex).lon);
            std::cout << "  " << std::left << std::setw(24) << p.name << " -> vertex "
                      << std::setw(6) << p.vertex << " (" << away << " m away)\n";
        }
    }

    // 3. One Dijkstra per exit; 4. read off each pickup point
    // table[i][j] = walking distance (m) from exit i to pickup point j
    std::vector<std::vector<double>> table(exits.size(), std::vector<double>(pickups.size()));
    std::cout << "\nDijkstra (heap) runs:\n";
    for (size_t i = 0; i < exits.size(); i++) {
        auto start = std::chrono::steady_clock::now();
        std::vector<double> dist = dijkstraHeap(g, exits[i].vertex);
        auto end = std::chrono::steady_clock::now();
        double ms = std::chrono::duration<double, std::milli>(end - start).count();
        std::cout << "  from " << std::setw(10) << exits[i].name << ": " << std::setprecision(3)
                  << ms << " ms\n" << std::setprecision(1);

        for (size_t j = 0; j < pickups.size(); j++) table[i][j] = dist[pickups[j].vertex];
    }

    // Print the table (rows = exits, columns = pickup points)
    std::cout << "\nWalking distance (m), exit -> pickup point:\n";
    std::cout << std::setw(12) << "";
    for (const Point& p : pickups) std::cout << std::right << std::setw(9) << p.name.substr(0, 2);
    std::cout << "   nearest\n";
    for (size_t i = 0; i < exits.size(); i++) {
        std::cout << std::left << std::setw(12) << exits[i].name;
        size_t best = 0;
        for (size_t j = 0; j < pickups.size(); j++) {
            if (table[i][j] == UNREACHABLE) std::cout << std::right << std::setw(9) << "none";
            else std::cout << std::right << std::setw(9) << table[i][j];
            if (table[i][j] < table[i][best]) best = j;
        }
        std::cout << "   " << pickups[best].name << "\n";
    }
    std::cout << "(";
    for (size_t j = 0; j < pickups.size(); j++)
        std::cout << (j ? ", " : "") << pickups[j].name;
    std::cout << ")\n";

    // Save as CSV: one row per (exit, pickup) pair, easy to read in C++ or a spreadsheet.
    std::ofstream out(outFile);
    if (!out) {
        std::cerr << "Cannot write " << outFile << "\n";
        return 1;
    }
    out << "exit,pickup,walk_m\n" << std::fixed << std::setprecision(1);
    for (size_t i = 0; i < exits.size(); i++)
        for (size_t j = 0; j < pickups.size(); j++)
            out << exits[i].name << "," << pickups[j].name << "," << table[i][j] << "\n";
    std::cout << "\nSaved " << outFile << "\n";
    return 0;
}
