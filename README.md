# Load-Balanced Ride-Hail Pickup Assignment After a Chase Center Event

*Shortest-path routing with a hand-written graph, binary heap and Dijkstra's algorithm, on real OpenStreetMap walking data (San Francisco).*

Final team project for **DA201 (Data Structures & Algorithms), Fall 2026**.
Team: **Donghae Park**, Gabin Park, Ryuto Shinoda.

![Assignment map](results/assignment_map.png)

## The problem

When a sold-out event ends at Chase Center (San Francisco), about **18,000 people** leave through two exits at once and walk to ride-hail / robotaxi pickup points. If everyone walks to the nearest pickup point, that one point is overloaded while others sit empty.

We model this as: **assign every attendee to a pickup point so walking distance stays short, while no pickup point goes over its capacity.**

| Input | Value |
| --- | --- |
| Exits | Gate_West (10,000 people), Gate_East (8,000 people) |
| Pickup points | 5 points on real streets, total capacity 18,500 |
| Map | OpenStreetMap walking network at 4 radii (500 m to 3 km) |

Exit coordinates are real; people per exit and pickup capacities are assumptions (see [docs/points_notes.md](docs/points_notes.md)).

## Approach

1. **Graph:** our own weighted, undirected **adjacency-list** graph built from OSM (vertex = intersection, edge = path segment in meters).
2. **Priority queue:** our own **binary min-heap** (no `std::priority_queue`).
3. **Shortest paths:** **Dijkstra's algorithm** with the heap (lazy deletion), run once per exit, giving an exit × pickup walking-distance table.
4. **Capacity assignment:** put every (exit, pickup) pair into the min-heap by distance; fill the closest pair first; when a pickup point is full, people move on to their next-closest point.

**Alternative we rejected:** array-based Dijkstra (scan all vertices for the minimum each step), O(V²). We implemented it anyway as a baseline to test correctness and measure the difference.

| | Heap Dijkstra (ours) | Array Dijkstra (baseline) |
| --- | --- | --- |
| Time | O((V + E) log V) | O(V² + E) |
| Space | O(V + E) | O(V + E) |

## Results

On the 2 km map (6,546 intersections, 9,462 edges):

| Exit | Pickup point | Walk (m) | People |
| --- | --- | --- | --- |
| Gate_West | P5_4thSt_North | 429.6 | 3,500 |
| Gate_West | P3_3rd_Mariposa | 468.4 | 4,500 |
| Gate_West | P4_Illinois_Mariposa | 536.7 | 2,000 |
| Gate_East | P1_TerryFrancois_16th | 85.0 | 3,000 |
| Gate_East | P2_TerryFrancois_North | 223.9 | 4,000 |
| Gate_East | P4_Illinois_Mariposa | 538.5 | 1,000 |

- **All 18,000 people assigned**, no pickup point over capacity, **average walk 354.1 m**.
- Nearest-only would average 174.7 m, but it would send all 18,000 people to P1 (capacity 3,000).
- For this instance the greedy result matches the optimum; in general an optimal assignment is a min-cost-flow problem (see Extensions).

### Performance: heap vs array Dijkstra

Time of one Dijkstra call (10 random sources × 3 repeats, Google Colab). Both versions return identical distances on every map.

| Radius | Intersections (V) | Heap (ms) | Array (ms) | Speed-up |
| --- | --- | --- | --- | --- |
| 500 m | 763 | 0.075 | 1.8 | 24× |
| 1 km | 2,003 | 0.30 | 15.1 | 50× |
| 2 km | 6,546 | 1.22 | 133.9 | 110× |
| 3 km | 13,729 | 2.04 | 591.8 | 290× |

![Benchmark chart](results/benchmark_chart.png)

The gap grows with map size, as the O(V²) vs O((V + E) log V) analysis predicts: road networks are sparse (E ≈ 1.4 V), so the array version's V² scan dominates.

## Correctness checks

- `test_heap`: 4 tests (ordering, node/distance pairing, empty heap, 10,000 random values come out sorted).
- `test_dijkstra`: 6 tests (hand-made graph, unreachable vertex, array version, **matches Bellman-Ford** on the real map, A→B = B→A, **heap == array** on the real map).
- `test_assignment`: 4 tests (expected result on our table, capacity never exceeded, overflow to next-closest point, too few seats reported as unassigned).

## Repository layout

```
code/      C++17 source, tests, Python helper scripts, Colab notebook, map data (nodes_*.csv, edges_*.csv), points.csv
results/   program outputs (.txt/.csv) and figures
docs/      where each exit / pickup value comes from (real vs assumed)
```

## Build and run

Requires `g++` with C++17. Run from the `code/` folder.

```bash
cd code
g++ -std=c++17 -O2 -o main graph.cpp dijkstra_heap.cpp main.cpp
./main nodes_2000m.csv edges_2000m.csv points.csv          # full result, writes assignment.csv

g++ -std=c++17 -O2 -o distance_table graph.cpp dijkstra_heap.cpp distance_table.cpp
./distance_table nodes_2000m.csv edges_2000m.csv points.csv # exit x pickup distance table

# tests
g++ -std=c++17 -O2 -o test_heap test_heap.cpp && ./test_heap
g++ -std=c++17 -O2 -o test_dijkstra graph.cpp dijkstra_heap.cpp dijkstra_array.cpp test_dijkstra.cpp && ./test_dijkstra nodes_2000m.csv edges_2000m.csv
g++ -std=c++17 -O2 -o test_assignment test_assignment.cpp && ./test_assignment

# benchmark (uses all 4 map sizes) + chart
g++ -std=c++17 -O2 -o benchmark graph.cpp dijkstra_heap.cpp dijkstra_array.cpp benchmark.cpp && ./benchmark
python3 plot_benchmark.py            # pip install matplotlib
python3 plot_assignment_map.py       # route map from assignment.csv
```

Other helpers: `load_test` (graph stats), `points_check` (snap points to the map). To re-download the map: `pip install osmnx && python3 download_osm.py 2000`. `DA201_project.ipynb` runs everything in Google Colab.

## Extensions

- **Optimal assignment** as min-cost flow (exits → pickups with capacities).
- **Real-time version:** update capacities as cars arrive; re-run assignment (Dijkstra results can be cached per exit).
- **Larger maps:** A* or contraction hierarchies when the network grows far beyond 3 km.
- Other uses: stadium/concert evacuation, school pickup zones, EV charger or shelter assignment.

## Who did what

| Part | Files | Author |
| --- | --- | --- |
| Map data download | `download_osm.py`, `nodes_*.csv`, `edges_*.csv` | Donghae |
| Adjacency-list graph | `graph.h`, `graph.cpp`, `load_test.cpp` | Donghae |
| Binary min-heap | `min_heap.h`, `test_heap.cpp` | Gabin |
| Exits and pickup points | `points.csv`, `docs/points_notes.md` | Ryuto (exit coordinates), Donghae (pickup points, capacities) |
| Point loading and checks | `points.h`, `points_check.cpp` | Donghae |
| Heap Dijkstra and distance table | `dijkstra.h`, `dijkstra_heap.cpp`, `distance_table.cpp`, `test_dijkstra.cpp` | Donghae |
| Array Dijkstra (baseline) | `dijkstra_array.cpp` | Ryuto |
| Capacity assignment | `assignment.h`, `test_assignment.cpp` | Gabin |
| Main program, route map, notebook | `main.cpp`, `plot_assignment_map.py`, `DA201_project.ipynb` | Donghae |
| Benchmark | `benchmark.cpp`, `plot_benchmark.py`, `results/benchmark*` | Donghae (program), Ryuto (official run and chart) |

## AI use

We used Claude (Anthropic) to help write the data download script, the first version of the graph loader, and drafts of several programs. Gemini (Google) was used while rewriting the array Dijkstra. Every member reviewed the code and can explain it.

## Data

Map data © OpenStreetMap contributors, available under the [Open Database License (ODbL)](https://www.openstreetmap.org/copyright).
