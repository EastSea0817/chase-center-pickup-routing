// min_heap.h
// Array-based binary min-heap for Dijkstra.
// Each entry is (dist, node): the heap is ordered by dist,
// and the node id always travels together with its dist.
//
// Public interface (agreed in Meeting 2):
//   push(dist, node)  - insert an entry                O(log n)
//   popMin()          - remove and return the smallest O(log n)
//   empty()           - true if there are no entries   O(1)

#ifndef MIN_HEAP_H
#define MIN_HEAP_H

#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

struct HeapItem {
    double dist;  // walking distance so far, in meters
    int node;     // intersection id
};

class MinHeap {
public:
    // Insert a new entry at the end, then move it up until
    // its parent is not larger than it.
    void push(double dist, int node) {
        data_.push_back({dist, node});
        siftUp(data_.size() - 1);
    }

    // Return the entry with the smallest dist.
    // Take the last entry, put it at the root, then move it down.
    HeapItem popMin() {
        if (data_.empty()) {
            throw std::out_of_range("popMin() on empty heap");
        }
        HeapItem smallest = data_[0];
        data_[0] = data_.back();
        data_.pop_back();
        if (!data_.empty()) {
            siftDown(0);
        }
        return smallest;
    }

    bool empty() const { return data_.empty(); }
    std::size_t size() const { return data_.size(); }

private:
    // Array layout: parent of i is (i-1)/2, children are 2i+1 and 2i+2.
    std::vector<HeapItem> data_;

    void siftUp(std::size_t i) {
        while (i > 0) {
            std::size_t parent = (i - 1) / 2;
            if (data_[parent].dist <= data_[i].dist) break;  // order is fine
            std::swap(data_[parent], data_[i]);
            i = parent;
        }
    }

    void siftDown(std::size_t i) {
        std::size_t n = data_.size();
        while (true) {
            std::size_t left = 2 * i + 1;
            std::size_t right = 2 * i + 2;
            std::size_t smallest = i;
            if (left < n && data_[left].dist < data_[smallest].dist) smallest = left;
            if (right < n && data_[right].dist < data_[smallest].dist) smallest = right;
            if (smallest == i) break;  // both children are larger, done
            std::swap(data_[i], data_[smallest]);
            i = smallest;
        }
    }
};

#endif
