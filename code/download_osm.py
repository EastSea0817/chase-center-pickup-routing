"""
Download the walking network around Chase Center from OpenStreetMap
and save it as nodes.csv and edges.csv for our C++ code.

Usage:
    pip install osmnx
    python download_osm.py            # default radius 2000 m
    python download_osm.py 1000       # radius in meters
"""
import sys
import csv
import osmnx as ox

CHASE_CENTER = (37.7680, -122.3877)  # (lat, lon), approximate center of the arena

radius = int(sys.argv[1]) if len(sys.argv) > 1 else 2000

print(f"Downloading walking network within {radius} m of Chase Center...")
G = ox.graph_from_point(CHASE_CENTER, dist=radius, network_type="walk", simplify=True)

# Walking is two-way, so use an undirected graph (one edge per street segment).
try:
    G = ox.convert.to_undirected(G)      # osmnx 2.x
except AttributeError:
    G = ox.utils_graph.get_undirected(G)  # osmnx 1.x

# Re-number OSM ids as 0..V-1 so the C++ code can use them as array indices.
osm_ids = list(G.nodes)
index_of = {osm_id: i for i, osm_id in enumerate(osm_ids)}

nodes_file = f"nodes_{radius}m.csv"
edges_file = f"edges_{radius}m.csv"

with open(nodes_file, "w", newline="") as f:
    w = csv.writer(f)
    w.writerow(["id", "osm_id", "lat", "lon"])
    for osm_id in osm_ids:
        d = G.nodes[osm_id]
        w.writerow([index_of[osm_id], osm_id, d["y"], d["x"]])

edge_count = 0
with open(edges_file, "w", newline="") as f:
    w = csv.writer(f)
    w.writerow(["from", "to", "length_m", "highway"])
    for u, v, d in G.edges(data=True):
        hw = d.get("highway", "")
        if isinstance(hw, list):
            hw = hw[0]
        w.writerow([index_of[u], index_of[v], round(d["length"], 2), hw])
        edge_count += 1

print(f"Saved {len(osm_ids)} nodes -> {nodes_file}")
print(f"Saved {edge_count} edges -> {edges_file}")
