// test_assignment.cpp
// Build: g++ -std=c++17 -O2 -Wall test_assignment.cpp -o test_assignment && ./test_assignment

#include <cmath>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

#include "assignment.h"

static int failures = 0;
static void check(bool ok, const char* name) {
    std::cout << (ok ? "PASS  " : "FAIL  ") << name << "\n";
    if (!ok) ++failures;
}

// Real data from the Nov 26 team update (distance table on the 2 km map).
static const std::vector<std::vector<double>> kWalk = {
    // P1     P2     P3     P4     P5
    {246.4, 344.1, 468.4, 536.7, 429.6},  // Gate_West
    {85.0, 223.9, 528.8, 538.5, 633.4}};  // Gate_East
static const std::vector<int> kPeople = {10000, 8000};
static const std::vector<int> kCap = {3000, 4000, 4500, 3500, 3500};

// Test 1: real data gives the table shown in the team update
static void testRealData() {
    AssignmentResult r = assignPeople(kWalk, kPeople, kCap);
    bool ok = r.moved[1][0] == 3000 &&  // East -> P1
              r.moved[1][1] == 4000 &&  // East -> P2
              r.moved[1][3] == 1000 &&  // East -> P4
              r.moved[0][4] == 3500 &&  // West -> P5
              r.moved[0][2] == 4500 &&  // West -> P3
              r.moved[0][3] == 2000 &&  // West -> P4
              r.seatsLeft[3] == 500 && std::fabs(r.avgWalk - 354.0) < 1.0;
    check(ok, "1. real data: matches team table, P4 has 500 left, avg ~354 m");
}

// Test 2: nobody is lost and no pickup goes over capacity
static void testInvariants() {
    AssignmentResult r = assignPeople(kWalk, kPeople, kCap);
    int total = 0;
    bool ok = true;
    for (std::size_t p = 0; p < kCap.size(); ++p) {
        total += r.pickupLoad[p];
        if (r.pickupLoad[p] > kCap[p]) ok = false;
    }
    check(ok && total == 18000 && r.unassigned[0] == 0 && r.unassigned[1] == 0,
          "2. all 18,000 placed, no pickup over capacity");
}

// Test 3 (own test): tiny made-up case, full -> next closest
//   1 gate, 100 people. P1 is closest (cap 60), P2 next (cap 100).
//   Expect 60 to P1 and the other 40 to P2.
static void testOverflowToNext() {
    AssignmentResult r = assignPeople({{10.0, 20.0}}, {100}, {60, 100});
    check(r.moved[0][0] == 60 && r.moved[0][1] == 40,
          "3. full point sends the rest to the next closest");
}

// Test 4 (own test): not enough seats -> leftover is reported, not lost
static void testNotEnoughSeats() {
    AssignmentResult r = assignPeople({{10.0, 20.0}}, {100}, {30, 30});
    check(r.pickupLoad[0] == 30 && r.pickupLoad[1] == 30 && r.unassigned[0] == 40,
          "4. not enough seats: 40 people reported as unassigned");
}

int main() {
    testRealData();
    testInvariants();
    testOverflowToNext();
    testNotEnoughSeats();

    // Print the result table (what the slide / demo shows)
    AssignmentResult r = assignPeople(kWalk, kPeople, kCap);
    const char* gate[] = {"Gate_West", "Gate_East"};
    std::cout << "\nGate       Pickup  Walk(m)  People\n";
    for (int g = 0; g < 2; ++g)
        for (int p = 0; p < 5; ++p)
            if (r.moved[g][p] > 0)
                std::cout << std::left << std::setw(11) << gate[g] << "P" << p + 1
                          << "      " << std::setw(9) << std::fixed << std::setprecision(1)
                          << kWalk[g][p] << r.moved[g][p] << "\n";
    std::cout << "\nPeople at each pickup (seats left):\n";
    for (int p = 0; p < 5; ++p)
        std::cout << "  P" << p + 1 << ": " << r.pickupLoad[p] << " (" << r.seatsLeft[p] << " left)\n";
    std::cout << "Average walk: " << std::setprecision(1) << r.avgWalk << " m\n";

    std::cout << (failures == 0 ? "\nAll 4 tests passed.\n" : "\nSome tests failed.\n");
    return failures == 0 ? 0 : 1;
}
