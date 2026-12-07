// points_check.cpp
// Reads points.csv (exits and pickup points), attaches each point to its
// nearest intersection on the map, and checks the people/capacity totals.
// Usage: ./points_check nodes_2000m.csv edges_2000m.csv points.csv
#include "graph.h"

#include <cmath>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

static double metersBetween(double lat1, double lon1, double lat2, double lon2) {
    const double PI = 3.14159265358979323846;
    double x = (lon2 - lon1) * 111320.0 * std::cos(lat1 * PI / 180.0);
    double y = (lat2 - lat1) * 110540.0;
    return std::sqrt(x * x + y * y);
}

int main(int argc, char* argv[]) {
    if (argc < 4) {
        std::cerr << "Usage: " << argv[0] << " nodes.csv edges.csv points.csv\n";
        return 1;
    }
    Graph g;
    if (!g.loadFromCSV(argv[1], argv[2])) return 1;

    std::ifstream in(argv[3]);
    if (!in) { std::cerr << "Cannot open " << argv[3] << "\n"; return 1; }
    std::string line;
    std::getline(in, line);  // header

    long long people = 0, capacity = 0;
    int exits = 0, pickups = 0;
    std::cout << "name        type    nearest vertex   meters away\n";
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;
        std::stringstream ss(line);
        std::string name, type, latS, lonS, numS;
        std::getline(ss, name, ','); std::getline(ss, type, ',');
        std::getline(ss, latS, ','); std::getline(ss, lonS, ',');
        std::getline(ss, numS, ',');
        double lat = std::stod(latS), lon = std::stod(lonS);
        int v = g.nearestVertex(lat, lon);
        double away = metersBetween(lat, lon, g.node(v).lat, g.node(v).lon);
        std::cout << name << "\t" << type << "\t" << v << "\t\t" << away
                  << (away > 100 ? "   <-- far from any path, check this point" : "") << "\n";
        if (type == "exit") { exits++; people += std::stoll(numS); }
        else { pickups++; capacity += std::stoll(numS); }
    }
    std::cout << "\nExits: " << exits << ", total people: " << people << "\n";
    std::cout << "Pickup points: " << pickups << ", total capacity: " << capacity << "\n";
    if (capacity < people) std::cout << "WARNING: capacity is smaller than people. Some people cannot be assigned.\n";
    else std::cout << "OK: there is enough capacity for everyone.\n";
    return 0;
}
