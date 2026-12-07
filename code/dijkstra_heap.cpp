// dijkstra_heap.cpp
// Dijkstra's algorithm using our own binary min-heap (min_heap.h).
//
// Idea: always finish the closest vertex we have not finished yet.
// The heap gives us that closest vertex in O(log n) instead of scanning
// all V vertices (which is what the array version does).
//
// Time:  O((V + E) log V). Every edge can push at most one entry, so the heap
//        holds at most about E entries, and each push/popMin is O(log E) = O(log V).
// Space: O(V) for dist and done, plus O(E) for the heap in the worst case.
#include "dijkstra.h"

#include "min_heap.h"

std::vector<double> dijkstraHeap(const Graph& g, int source) {
    int V = g.numVertices();
    std::vector<double> dist(V, UNREACHABLE);  // best distance found so far
    std::vector<bool> done(V, false);          // true once dist[v] is final

    MinHeap heap;
    dist[source] = 0;
    heap.push(0, source);

    while (!heap.empty()) {
        HeapItem top = heap.popMin();  // closest vertex still in the heap
        int u = top.node;

        // "Lazy deletion": our heap has no decrease-key, so when we find a
        // shorter path to a vertex we just push it again. The old, longer
        // entry is still in the heap; when it comes out later we skip it here.
        if (done[u]) continue;
        done[u] = true;  // dist[u] can no longer get smaller (all weights >= 0)

        // Relax every path segment leaving u.
        for (const Edge& e : g.neighbors(u)) {
            double newDist = dist[u] + e.length;
            if (newDist < dist[e.to]) {
                dist[e.to] = newDist;
                heap.push(newDist, e.to);
            }
        }
    }
    return dist;
}
