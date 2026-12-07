// dijkstra.h
// Shortest walking distance from one start vertex to every vertex.
//
// Shared interface so the two versions can be compared and benchmarked:
//   dijkstraHeap  (dijkstra_heap.cpp, Donghae)  - uses our MinHeap, O((V + E) log V)
//   dijkstraArray (dijkstra_array.cpp, Ryuto)   - scans an array for the minimum, O(V^2)
// Both take the same input and return the same output, so for any start vertex
// the two result vectors must be equal (up to floating-point rounding).
#ifndef DIJKSTRA_H
#define DIJKSTRA_H

#include <limits>
#include <vector>

#include "graph.h"

// Distance used for a vertex that cannot be reached from the start.
const double UNREACHABLE = std::numeric_limits<double>::infinity();

// Returns dist, where dist[v] = shortest walking distance in meters from
// `source` to v (dist[source] = 0, UNREACHABLE if there is no path).
std::vector<double> dijkstraHeap(const Graph& g, int source);
std::vector<double> dijkstraArray(const Graph& g, int source);

#endif
