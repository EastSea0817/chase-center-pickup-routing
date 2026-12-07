// graph.h
// Weighted, undirected graph stored as adjacency lists.
// Vertices are intersections (0 .. V-1), edges are walkable path segments,
// and each edge weight is the walking length in meters.
#ifndef GRAPH_H
#define GRAPH_H

#include <string>
#include <vector>

struct Edge {
    int to;          // the vertex at the other end of this path segment
    double length;   // walking length in meters (edge weight)
};

struct Node {
    long long osmId; // original OpenStreetMap id
    double lat;
    double lon;
};

class Graph {
public:
    // Reads nodes_*.csv and edges_*.csv. Returns false if a file cannot be opened.
    bool loadFromCSV(const std::string& nodesFile, const std::string& edgesFile);

    // Adds one undirected edge (stored in both u's and v's list).
    void addEdge(int u, int v, double length);

    int numVertices() const { return static_cast<int>(adj.size()); }
    int numEdges() const { return edgeCount; }
    int skippedSelfLoops() const { return selfLoops; }

    // All path segments leaving vertex u.
    const std::vector<Edge>& neighbors(int u) const { return adj[u]; }
    const Node& node(int u) const { return nodes[u]; }

    // Index of the vertex closest to (lat, lon). Used to attach exits and pickup points.
    int nearestVertex(double lat, double lon) const;

private:
    std::vector<std::vector<Edge>> adj;  // adj[u] = list of edges from u
    std::vector<Node> nodes;
    int edgeCount = 0;
    int selfLoops = 0;
};

#endif
