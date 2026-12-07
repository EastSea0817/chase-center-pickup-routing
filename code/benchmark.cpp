// benchmark.cpp
// Times heap Dijkstra vs array Dijkstra on all 4 map sizes (500 m, 1 km, 2 km, 3 km).
//
// What is timed: ONLY the Dijkstra call (loading the map is not counted).
// For each map: the same 10 random start vertices (fixed seed) for both versions,
// each start repeated 3 times; we report the average ms per run.
// We also check that both versions give the same distances.
//
// Usage: ./benchmark [benchmark.csv]
//   expects nodes_500m.csv / edges_500m.csv ... nodes_3000m.csv / edges_3000m.csv
//   in the current folder. Writes one row per map size.
#include <chrono>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <vector>

#include "dijkstra.h"
#include "graph.h"

using DijkstraFn = std::vector<double> (*)(const Graph&, int);

// Average milliseconds per Dijkstra run over all starts x repeats.
static double timeIt(DijkstraFn f, const Graph& g, const std::vector<int>& starts, int repeats) {
    double totalMs = 0;
    for (int s : starts) {
        for (int r = 0; r < repeats; r++) {
            auto t0 = std::chrono::steady_clock::now();
            std::vector<double> d = f(g, s);
            auto t1 = std::chrono::steady_clock::now();
            totalMs += std::chrono::duration<double, std::milli>(t1 - t0).count();
            if (d.empty()) std::cout << "";  // keep the result "used"
        }
    }
    return totalMs / (starts.size() * repeats);
}

int main(int argc, char* argv[]) {
    std::string outFile = argc >= 2 ? argv[1] : "benchmark.csv";
    const int radii[] = {500, 1000, 2000, 3000};
    const int STARTS = 10, REPEATS = 3;

    std::ofstream out(outFile);
    out << "radius_m,vertices,edges,heap_ms,array_ms,speedup\n";
    std::cout << std::fixed << std::setprecision(3);
    std::cout << "radius  vertices   edges   heap_ms   array_ms   array/heap   same?\n";

    for (int radius : radii) {
        std::string r = std::to_string(radius) + "m";
        Graph g;
        if (!g.loadFromCSV("nodes_" + r + ".csv", "edges_" + r + ".csv")) return 1;

        std::mt19937 rng(201);
        std::uniform_int_distribution<int> pick(0, g.numVertices() - 1);
        std::vector<int> starts;
        for (int i = 0; i < STARTS; i++) starts.push_back(pick(rng));

        // Correctness check before timing.
        bool same = true;
        for (int s : starts) {
            std::vector<double> h = dijkstraHeap(g, s), a = dijkstraArray(g, s);
            for (int v = 0; v < g.numVertices(); v++) {
                bool bothInf = h[v] == UNREACHABLE && a[v] == UNREACHABLE;
                if (!bothInf && std::fabs(h[v] - a[v]) > 1e-6) same = false;
            }
        }

        double heapMs = timeIt(dijkstraHeap, g, starts, REPEATS);
        double arrayMs = timeIt(dijkstraArray, g, starts, REPEATS);

        std::cout << std::setw(5) << radius << "  " << std::setw(8) << g.numVertices() << "  "
                  << std::setw(6) << g.numEdges() << "  " << std::setw(8) << heapMs << "  "
                  << std::setw(9) << arrayMs << "  " << std::setw(10) << std::setprecision(1)
                  << arrayMs / heapMs << "x" << std::setprecision(3) << "   " << (same ? "yes" : "NO") << "\n";
        out << radius << "," << g.numVertices() << "," << g.numEdges() << "," << heapMs << ","
            << arrayMs << "," << arrayMs / heapMs << "\n";
    }
    std::cout << "Saved " << outFile << "\n";
    return 0;
}
