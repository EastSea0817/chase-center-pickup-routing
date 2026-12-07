// dijkstra_array.cpp
// Written by Ryuto (Dec 2) in his own style, rewriting the Nov 26 reference draft
// by Donghae (Gemini helped in Colab). Same interface as dijkstraHeap in dijkstra.h.
//
// Array-based Dijkstras algorithm (baseline for benchmarking against the heap version).
//
// Core idea:
//   Repeatedly pick the closest unvisited intersection, mark it finalized,
//   and update the shortest known distance to each of its neighbors.
//   Unlike the min-heap version (O((V + E) log V)), finding the next closest
//   intersection scans the entire distance array every step, taking O(V) per step.
//
// Complexity:
//   Time:  O(V^2 + E) -> V outer steps * O(V) linear scan + O(E) edge relaxations
//   Space: O(V)       -> only minDist and finalized arrays (no heap overhead)

#include "dijkstra.h"

std::vector<double> dijkstraArray(const Graph& g, int source) {
    const int numNodes = g.numVertices();

    // Shortest distance found so far from source to each intersection.
    std::vector<double> minDist(numNodes, UNREACHABLE);
    // Tracks whether an intersection's shortest distance is already finalized.
    std::vector<bool> finalized(numNodes, false);

    minDist[source] = 0.0;

    // Finalize at most one intersection per iteration.
    for (int step = 0; step < numNodes; ++step) {
        // Linear scan over all intersections to find the closest unvisited node: O(V).
        int closestNode = -1;
        for (int candidate = 0; candidate < numNodes; ++candidate) {
            if (finalized[candidate]) continue;
            if (closestNode == -1 || minDist[candidate] < minDist[closestNode]) {
                closestNode = candidate;
            }
        }

        // Stop early if no reachable unvisited intersections remain.
        if (closestNode == -1 || minDist[closestNode] == UNREACHABLE) {
            break;
        }
        finalized[closestNode] = true;

        // Relax all outgoing walk segments from the newly finalized intersection.
        for (const Edge& edge : g.neighbors(closestNode)) {
            const double candidateDist = minDist[closestNode] + edge.length;
            if (candidateDist < minDist[edge.to]) {
                minDist[edge.to] = candidateDist;
            }
        }
    }

    return minDist;
}
