// load_test.cpp
// Loads one graph size and prints basic statistics, to check the loader works.
// Usage: ./load_test nodes_2000m.csv edges_2000m.csv
#include "graph.h"

#include <chrono>
#include <iostream>

int main(int argc, char* argv[]) {
    if (argc < 3) {
        std::cerr << "Usage: " << argv[0] << " <nodes.csv> <edges.csv>\n";
        return 1;
    }
    Graph g;
    auto start = std::chrono::steady_clock::now();
    if (!g.loadFromCSV(argv[1], argv[2])) return 1;
    auto end = std::chrono::steady_clock::now();
    double ms = std::chrono::duration<double, std::milli>(end - start).count();

    int minDeg = g.numVertices() > 0 ? 1 << 30 : 0, maxDeg = 0;
    double totalLength = 0;
    for (int u = 0; u < g.numVertices(); u++) {
        int d = static_cast<int>(g.neighbors(u).size());
        if (d < minDeg) minDeg = d;
        if (d > maxDeg) maxDeg = d;
        for (const Edge& e : g.neighbors(u)) totalLength += e.length;
    }
    totalLength /= 2;  // each undirected edge was counted from both ends

    std::cout << "Vertices (intersections): " << g.numVertices() << "\n";
    std::cout << "Edges (path segments):    " << g.numEdges() << "\n";
    std::cout << "Self-loops skipped:       " << g.skippedSelfLoops() << "\n";
    std::cout << "Degree min / max / avg:   " << minDeg << " / " << maxDeg << " / "
              << (g.numVertices() ? 2.0 * g.numEdges() / g.numVertices() : 0) << "\n";
    std::cout << "Total path length (km):   " << totalLength / 1000 << "\n";

    // Chase Center (approximate center of the arena)
    int cc = g.nearestVertex(37.7680, -122.3877);
    std::cout << "Vertex nearest Chase Center: " << cc << " (" << g.node(cc).lat << ", "
              << g.node(cc).lon << "), " << g.neighbors(cc).size() << " neighbors\n";
    std::cout << "Load time (ms):           " << ms << "\n";
    return 0;
}
