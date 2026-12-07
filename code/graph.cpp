// graph.cpp
#include "graph.h"

#include <cmath>
#include <fstream>
#include <iostream>
#include <sstream>

static const double PI = 3.14159265358979323846;

// Splits one CSV line on commas (our files have no quoted fields).
// Files written on Windows end lines with "\r\n", so a trailing '\r' is removed first.
static std::vector<std::string> splitCSV(std::string line) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    std::vector<std::string> fields;
    std::stringstream ss(line);
    std::string field;
    while (std::getline(ss, field, ',')) fields.push_back(field);
    return fields;
}

void Graph::addEdge(int u, int v, double length) {
    adj[u].push_back({v, length});
    adj[v].push_back({u, length});
    edgeCount++;
}

bool Graph::loadFromCSV(const std::string& nodesFile, const std::string& edgesFile) {
    std::ifstream nin(nodesFile);
    if (!nin) {
        std::cerr << "Cannot open " << nodesFile << "\n";
        return false;
    }
    std::string line;
    std::getline(nin, line);  // header: id,osm_id,lat,lon
    while (std::getline(nin, line)) {
        if (line.empty() || line == "\r") continue;
        std::vector<std::string> f = splitCSV(line);
        int id = std::stoi(f[0]);
        if (id >= static_cast<int>(nodes.size())) nodes.resize(id + 1);
        nodes[id] = {std::stoll(f[1]), std::stod(f[2]), std::stod(f[3])};
    }
    adj.assign(nodes.size(), {});

    std::ifstream ein(edgesFile);
    if (!ein) {
        std::cerr << "Cannot open " << edgesFile << "\n";
        return false;
    }
    std::getline(ein, line);  // header: from,to,length_m,highway
    while (std::getline(ein, line)) {
        if (line.empty() || line == "\r") continue;
        std::vector<std::string> f = splitCSV(line);
        int u = std::stoi(f[0]);
        int v = std::stoi(f[1]);
        double len = std::stod(f[2]);
        if (u == v) {        // a loop back to the same intersection never helps a shortest path
            selfLoops++;
            continue;
        }
        addEdge(u, v, len);
    }
    return true;
}

int Graph::nearestVertex(double lat, double lon) const {
    int best = -1;
    double bestDist = 1e18;
    double cosLat = std::cos(lat * PI / 180.0);
    for (int i = 0; i < numVertices(); i++) {
        double dy = nodes[i].lat - lat;
        double dx = (nodes[i].lon - lon) * cosLat;
        double d = dx * dx + dy * dy;
        if (d < bestDist) {
            bestDist = d;
            best = i;
        }
    }
    return best;
}
