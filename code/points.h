// points.h
// Reads points.csv: exits (with number of people) and pickup points (with capacity).
#ifndef POINTS_H
#define POINTS_H

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct Point {
    std::string name;
    std::string type;  // "exit" or "pickup"
    double lat;
    double lon;
    long long amount;  // people for an exit, capacity for a pickup point
    int vertex = -1;   // nearest graph vertex (filled in later)
};

// Returns false if the file cannot be opened.
inline bool readPoints(const std::string& file, std::vector<Point>& exits,
                       std::vector<Point>& pickups) {
    std::ifstream in(file);
    if (!in) {
        std::cerr << "Cannot open " << file << "\n";
        return false;
    }
    std::string line;
    std::getline(in, line);  // header: name,type,lat,lon,people_or_capacity
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;
        std::stringstream ss(line);
        std::string name, type, lat, lon, amount;
        std::getline(ss, name, ',');
        std::getline(ss, type, ',');
        std::getline(ss, lat, ',');
        std::getline(ss, lon, ',');
        std::getline(ss, amount, ',');
        Point p{name, type, std::stod(lat), std::stod(lon), std::stoll(amount)};
        if (type == "exit") exits.push_back(p);
        else pickups.push_back(p);
    }
    return true;
}

#endif
