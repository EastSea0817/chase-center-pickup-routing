# points.csv: where each value comes from

Map used for checking: `code/nodes_2000m.csv` + `edges_2000m.csv` (2 km walk network, OpenStreetMap). Every point snaps to an intersection within 18 m (see `results/points_check_output.txt`).

## Exits (2) — coordinates REAL (from Ryuto), people per exit ASSUMED

Chase Center has two main public entrances: the West Entrance off 3rd St (Thrive City plaza in front) and the East Entrance near 16th St & Terry A. Francois Blvd (Sports Fan Focus entrance guide). Ryuto's points match both.

| name | lat, lon | people | source |
| --- | --- | --- | --- |
| Gate_West | 37.768019, -122.388519 | 10,000 | Ryuto: "Western gate" = West Entrance (3rd St / Thrive City) |
| Gate_East | 37.767833, -122.386333 | 8,000 | Ryuto: "Eastern gate & bus stop" = East Entrance (near 16th & Terry Francois) |

- Total 18,000 = Chase Center's approximate full capacity (real, ~18,000 seats).
- The split is ASSUMED: the west side faces 3rd St and the Muni T-line stop, so it gets a bit more people.
- Ryuto's unlabeled point (37.768167, -122.389000) is on the 3rd St sidewalk, ~45 m from the West Entrance. There is no separate public gate there, so we dropped it (it is the street edge of the same West Entrance area).
- Ryuto's "Closest cross" (37.767194, -122.386333) is the intersection of 16th St and Terry A. Francois Blvd, not a gate. We use it as pickup point P1.

## Pickup points (5) — locations chosen by us (based on real streets), capacities ASSUMED

| name | lat, lon | capacity | why here |
| --- | --- | --- | --- |
| P1_TerryFrancois_16th | 37.767194, -122.386333 | 3,000 | Ryuto's "closest cross". Terry A. Francois Blvd is the real designated passenger loading zone (Uber guide, SF Chronicle 2019). |
| P2_TerryFrancois_North | 37.770000, -122.386500 | 4,000 | Same street, north of South St, so cars are not stuck at the arena door. |
| P3_3rd_Mariposa | 37.764300, -122.388800 | 4,500 | "Walk a few blocks" option to the south. Ride-hail pickups are barred on 3rd St / 16th St / Warriors Way next to the arena (SF Chronicle 2019), so we go down to Mariposa. |
| P4_Illinois_Mariposa | 37.764400, -122.387100 | 3,500 | Second south option, one block east of P3. |
| P5_4thSt_North | 37.769700, -122.391200 | 3,500 | Northwest option on 4th St (UCSF Mission Bay side). |

- Total capacity 18,500 is a little MORE than 18,000 people, so everyone can be placed (points_check prints OK).
- P1 is the closest point for both gates but holds only 3,000, so it fills first and the "full -> next nearest" rule must kick in. That is what our demo should show.
- Capacities are ASSUMED (no public data on how many riders each curb can serve per event). Bigger numbers go to longer streets.

## Sources
- Exit coordinates: Ryuto SHINODA (team member).
- Entrance names/sides: Sports Fan Focus, "Chase Center Entrance & Portal Guide" https://sportsfanfocus.com/chase-center-entrances/ (third-party guide).
- Walk network: OpenStreetMap via osmnx (`code/download_osm.py`).
- Rideshare rules: Uber, "Ride with Uber to Chase Center" (2019) https://www.uber.com/us/en/blog/ride-with-uber-to-chase-center/ ; SF Chronicle Chase Center transportation guide (2019) https://projects.sfchronicle.com/guides/chase-center/transportation . Both are from 2019, so current zones may differ.
