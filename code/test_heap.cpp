// test_heap.cpp - the 4 tests from Meeting 2
// Build: g++ -std=c++17 -O2 test_heap.cpp -o test_heap && ./test_heap

#include <algorithm>
#include <iostream>
#include <random>
#include <vector>

#include "min_heap.h"

static int failures = 0;

static void check(bool ok, const char* name) {
    std::cout << (ok ? "PASS  " : "FAIL  ") << name << "\n";
    if (!ok) ++failures;
}

// Test 1: 5, 3, 8, 1 comes out as 1, 3, 5, 8
static void testOrder() {
    MinHeap h;
    for (double d : {5.0, 3.0, 8.0, 1.0}) h.push(d, 0);
    std::vector<double> out;
    while (!h.empty()) out.push_back(h.popMin().dist);
    check(out == std::vector<double>({1, 3, 5, 8}), "1. order 5,3,8,1 -> 1,3,5,8");
}

// Test 2: the node number stays with its distance
static void testNodeStaysWithDist() {
    MinHeap h;
    h.push(5.0, 50);
    h.push(3.0, 30);
    h.push(8.0, 80);
    h.push(1.0, 10);
    bool ok = true;
    while (!h.empty()) {
        HeapItem it = h.popMin();
        if (it.node != static_cast<int>(it.dist * 10)) ok = false;
    }
    check(ok, "2. node stays with its distance");
}

// Test 3: empty heap behaves correctly
static void testEmpty() {
    MinHeap h;
    bool ok = h.empty();
    h.push(2.0, 7);
    ok = ok && !h.empty();
    h.popMin();
    ok = ok && h.empty();
    bool threw = false;
    try {
        h.popMin();
    } catch (const std::out_of_range&) {
        threw = true;
    }
    check(ok && threw, "3. empty heap works (and popMin on empty throws)");
}

// Test 4: 10,000 random numbers come out sorted
static void testRandomSorted() {
    std::mt19937 rng(12345);
    std::uniform_real_distribution<double> dist(0.0, 1e6);
    MinHeap h;
    std::vector<double> expected;
    for (int i = 0; i < 10000; ++i) {
        double d = dist(rng);
        expected.push_back(d);
        h.push(d, i);
    }
    std::sort(expected.begin(), expected.end());
    std::vector<double> out;
    while (!h.empty()) out.push_back(h.popMin().dist);
    check(out == expected, "4. 10,000 random numbers come out sorted");
}

int main() {
    testOrder();
    testNodeStaysWithDist();
    testEmpty();
    testRandomSorted();
    std::cout << (failures == 0 ? "\nAll 4 tests passed.\n" : "\nSome tests failed.\n");
    return failures == 0 ? 0 : 1;
}
