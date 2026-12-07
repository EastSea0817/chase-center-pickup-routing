// main.cpp
// Runs the whole project on one map:
//   1. load the walking graph (adjacency list)
//   2. read exits and pickup points (points.csv), snap each to the nearest vertex
//   3. one heap Dijkstra per exit -> exit x pickup distance table
//   4. capacity assignment (closest pair first, using our MinHeap)
//   5. print the result and save assignment.csv
//
// Usage: ./main nodes_2000m.csv edges_2000m.csv points.csv [assignment.csv]
#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <vector>

#include "assignment.h"
#include "dijkstra.h"
#include "graph.h"
#include "points.h"

int main(int argc, char* argv[]) {
    if (argc < 4) {
        std::cerr << "Usage: " << argv[0] << " nodes.csv edges.csv points.csv [assignment.csv]\n";
        return 1;
    }
    std::string outFile = argc >= 5 ? argv[4] : "assignment.csv";

    // 1. Graph
    auto t0 = std::chrono::steady_clock::now();
    Graph g;
    if (!g.loadFromCSV(argv[1], argv[2])) return 1;
    auto t1 = std::chrono::steady_clock::now();

    // 2. Points
    std::vector<Point> exits, pickups;
    if (!readPoints(argv[3], exits, pickups)) return 1;
    for (Point& p : exits) p.vertex = g.nearestVertex(p.lat, p.lon);
    for (Point& p : pickups) p.vertex = g.nearestVertex(p.lat, p.lon);

    // 3. Distance table: one Dijkstra per exit
    std::vector<std::vector<double>> dist(exits.size());
    for (size_t i = 0; i < exits.size(); i++) {
        std::vector<double> d = dijkstraHeap(g, exits[i].vertex);
        for (const Point& p : pickups) dist[i].push_back(d[p.vertex]);
    }
    auto t2 = std::chrono::steady_clock::now();

    // 4. Assignment
    std::vector<int> people, capacity;
    for (const Point& p : exits) people.push_back(static_cast<int>(p.amount));
    for (const Point& p : pickups) capacity.push_back(static_cast<int>(p.amount));
    AssignmentResult r = assignPeople(dist, people, capacity);
    auto t3 = std::chrono::steady_clock::now();

    // 5. Output
    auto ms = [](auto a, auto b) { return std::chrono::duration<double, std::milli>(b - a).count(); };
    std::cout << std::fixed << std::setprecision(1);
    std::cout << "Map: " << g.numVertices() << " intersections, " << g.numEdges() << " path segments\n";
    std::cout << "Exits: " << exits.size() << ", pickup points: " << pickups.size() << "\n\n";

    std::cout << "Assignment (closest exit-pickup pair first, capacity respected):\n";
    std::cout << std::left << std::setw(12) << "exit" << std::setw(26) << "pickup"
              << std::right << std::setw(8) << "walk_m" << std::setw(9) << "people" << "\n";
    std::ofstream out(outFile);
    out << "exit,pickup,walk_m,people\n" << std::fixed << std::setprecision(1);
    double personMeters = 0, nearestOnly = 0;
    long long total = 0;
    for (size_t i = 0; i < exits.size(); i++) {
        double best = UNREACHABLE;
        for (size_t j = 0; j < pickups.size(); j++) {
            best = std::min(best, dist[i][j]);
            if (r.moved[i][j] == 0) continue;
            std::cout << std::left << std::setw(12) << exits[i].name << std::setw(26) << pickups[j].name
                      << std::right << std::setw(8) << dist[i][j] << std::setw(9) << r.moved[i][j] << "\n";
            out << exits[i].name << "," << pickups[j].name << "," << dist[i][j] << "," << r.moved[i][j] << "\n";
            personMeters += dist[i][j] * r.moved[i][j];
            total += r.moved[i][j];
        }
        nearestOnly += best * exits[i].amount;
    }

    std::cout << "\nLoad per pickup point:\n";
    for (size_t j = 0; j < pickups.size(); j++) {
        long long used = 0;
        for (size_t i = 0; i < exits.size(); i++) used += r.moved[i][j];
        std::cout << "  " << std::left << std::setw(26) << pickups[j].name << std::right << std::setw(6)
                  << used << " / " << pickups[j].amount << (used == pickups[j].amount ? "  FULL" : "") << "\n";
    }
    long long unassigned = 0;
    for (int left : r.unassigned) unassigned += left;
    std::cout << "\nPeople assigned: " << total << ", unassigned: " << unassigned << "\n";
    std::cout << "Average walk: " << personMeters / total << " m (if everyone went to their nearest point, ignoring capacity: "
              << nearestOnly / total << " m, but that point would get " << total << " people)\n";
    std::cout << std::setprecision(2) << "Time: load " << ms(t0, t1) << " ms, Dijkstra x" << exits.size() << " "
              << ms(t1, t2) << " ms, assignment " << ms(t2, t3) << " ms\n";
    std::cout << "Saved " << outFile << "\n";
    return 0;
}
