// test_dijkstra.cpp
// Checks that dijkstraHeap and dijkstraArray give correct shortest distances.
//   Test 1: a tiny hand-made graph where we know the answer.
//   Test 2: a vertex with no path to it stays UNREACHABLE.
//   Test 3: the array version gives the same answers on the tiny graph.
//   Test 4: on a real map, compare with Bellman-Ford (a slow but very simple
//           shortest-path method: keep relaxing every edge until nothing changes).
//   Test 5: on a real map, distance A->B equals B->A (paths are two-way).
//   Test 6: on a real map, array version == heap version from 10 random starts.
// Usage: ./test_dijkstra [nodes.csv edges.csv]   (tests 4-6 need the map files)
#include <cmath>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <random>
#include <vector>

#include "dijkstra.h"
#include "graph.h"

static int failures = 0;

static void check(bool ok, const char* name) {
    std::cout << (ok ? "PASS  " : "FAIL  ") << name << "\n";
    if (!ok) ++failures;
}

static bool close(double a, double b) {
    if (a == UNREACHABLE || b == UNREACHABLE) return a == b;
    return std::fabs(a - b) < 1e-6;
}

// Writes a tiny graph to CSV so we can load it with the normal loader.
//
//   0 --4-- 1
//   |       |
//   1       1        vertex 4 has no edges (unreachable)
//   |       |
//   2 --1-- 3
//
// Shortest 0 -> 1 is 0-2-3-1 = 3, not the direct edge of 4.
static Graph tinyGraph() {
    {
        std::ofstream n("tiny_nodes.csv");
        n << "id,osm_id,lat,lon\n";
        for (int i = 0; i < 5; i++) n << i << "," << i << ",0,0\n";
        std::ofstream e("tiny_edges.csv");
        e << "from,to,length_m,highway\n"
          << "0,1,4,x\n0,2,1,x\n2,3,1,x\n3,1,1,x\n";
    }
    Graph g;
    g.loadFromCSV("tiny_nodes.csv", "tiny_edges.csv");
    std::remove("tiny_nodes.csv");
    std::remove("tiny_edges.csv");
    return g;
}

static std::vector<double> bellmanFord(const Graph& g, int source) {
    std::vector<double> dist(g.numVertices(), UNREACHABLE);
    dist[source] = 0;
    bool changed = true;
    while (changed) {
        changed = false;
        for (int u = 0; u < g.numVertices(); u++) {
            if (dist[u] == UNREACHABLE) continue;
            for (const Edge& e : g.neighbors(u)) {
                if (dist[u] + e.length < dist[e.to] - 1e-9) {
                    dist[e.to] = dist[u] + e.length;
                    changed = true;
                }
            }
        }
    }
    return dist;
}

int main(int argc, char* argv[]) {
    Graph tiny = tinyGraph();
    std::vector<double> d = dijkstraHeap(tiny, 0);
    check(close(d[0], 0) && close(d[1], 3) && close(d[2], 1) && close(d[3], 2),
          "1. tiny graph: 0->1 = 3 (via 2,3), not the direct edge 4");
    check(d[4] == UNREACHABLE, "2. vertex with no path stays UNREACHABLE");
    std::vector<double> da = dijkstraArray(tiny, 0);
    check(close(da[1], 3) && close(da[3], 2) && da[4] == UNREACHABLE,
          "3. array version: same answers on the tiny graph");

    if (argc < 3) {
        std::cout << "(skipping tests 4-6: give nodes.csv edges.csv to run them)\n";
    } else {
        Graph g;
        if (!g.loadFromCSV(argv[1], argv[2])) return 1;
        std::mt19937 rng(201);
        std::uniform_int_distribution<int> pick(0, g.numVertices() - 1);

        bool allMatch = true;
        for (int t = 0; t < 5; t++) {  // 5 random start vertices
            int s = pick(rng);
            std::vector<double> a = dijkstraHeap(g, s), b = bellmanFord(g, s);
            for (int v = 0; v < g.numVertices(); v++)
                if (!close(a[v], b[v])) allMatch = false;
        }
        check(allMatch, "4. real map: same as Bellman-Ford from 5 random starts");

        bool symmetric = true;
        for (int t = 0; t < 20; t++) {
            int a = pick(rng), b = pick(rng);
            if (!close(dijkstraHeap(g, a)[b], dijkstraHeap(g, b)[a])) symmetric = false;
        }
        check(symmetric, "5. real map: dist(A->B) == dist(B->A) for 20 random pairs");

        bool same = true;
        for (int t = 0; t < 10; t++) {
            int s = pick(rng);
            std::vector<double> h = dijkstraHeap(g, s), a = dijkstraArray(g, s);
            for (int v = 0; v < g.numVertices(); v++)
                if (!close(h[v], a[v])) same = false;
        }
        check(same, "6. real map: array version == heap version from 10 random starts");
    }

    if (failures == 0) std::cout << "All tests passed.\n";
    else std::cout << failures << " test(s) FAILED.\n";
    return failures == 0 ? 0 : 1;
}
