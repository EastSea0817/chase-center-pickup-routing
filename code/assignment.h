// assignment.h
// Capacity assignment: send each gate's people to the closest pickup point
// that still has room; when a point is full, the rest go to the next closest.
//
// Rule (same as the Nov 26 team update): put ALL (gate, pickup) pairs into our
// MinHeap keyed by walking distance. Repeatedly take the closest pair and send
// as many people as fit (min of people still waiting at the gate, seats left
// at the pickup). Stop when the heap is empty.
//
// Why closest pair first (and not "one gate at a time")?
//   It is fair to both gates: a gate that is processed first would grab the
//   best pickup points and leave the other gate with the leftovers.
//
// Time:  G gates x K pickups = G*K pairs. Each pair is pushed once and popped
//        once -> O(G*K log(G*K)). Here 2 x 5 = 10 pairs, so it is tiny.
// Space: O(G*K) for the heap + the result matrix.

#ifndef ASSIGNMENT_H
#define ASSIGNMENT_H

#include <algorithm>
#include <vector>

#include "min_heap.h"

struct AssignmentResult {
    // moved[g][p] = number of people from gate g sent to pickup p
    std::vector<std::vector<int>> moved;
    std::vector<int> pickupLoad;   // people at each pickup
    std::vector<int> seatsLeft;    // seats left at each pickup
    std::vector<int> unassigned;   // people per gate who found no seat
    double avgWalk = 0.0;          // average walking distance (m) of assigned people
};

// walk[g][p] : walking distance (m) from gate g to pickup p
// people[g]  : people leaving gate g
// capacity[p]: seats at pickup p
inline AssignmentResult assignPeople(const std::vector<std::vector<double>>& walk,
                                     const std::vector<int>& people,
                                     const std::vector<int>& capacity) {
    const int G = static_cast<int>(people.size());
    const int K = static_cast<int>(capacity.size());

    AssignmentResult r;
    r.moved.assign(G, std::vector<int>(K, 0));
    r.seatsLeft = capacity;
    r.pickupLoad.assign(K, 0);

    std::vector<int> waiting = people;  // people at each gate not yet placed

    // The heap's "node" field stores the pair id: g * K + p.
    MinHeap heap;
    for (int g = 0; g < G; ++g)
        for (int p = 0; p < K; ++p) heap.push(walk[g][p], g * K + p);

    double totalWalk = 0.0;
    long long placed = 0;

    while (!heap.empty()) {
        HeapItem it = heap.popMin();      // closest pair left
        int g = it.node / K;
        int p = it.node % K;

        int n = std::min(waiting[g], r.seatsLeft[p]);
        if (n <= 0) continue;             // gate empty or pickup full: skip pair

        r.moved[g][p] += n;
        waiting[g] -= n;
        r.seatsLeft[p] -= n;
        r.pickupLoad[p] += n;
        totalWalk += it.dist * n;
        placed += n;
    }

    r.unassigned = waiting;
    r.avgWalk = placed > 0 ? totalWalk / static_cast<double>(placed) : 0.0;
    return r;
}

#endif
