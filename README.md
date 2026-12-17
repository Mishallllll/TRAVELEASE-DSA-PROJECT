# TravelEase - Travel Route Planner (DSA Final Project)

A C++ console program that finds the best route between 10 cities by road, rail and air.
Everything is built by hand from structs, linked lists, arrays, a min-heap, a stack and a
circular queue. No vectors or other STL containers are used.

## Build and run
```
g++ -std=c++11 -Wall -Wextra -o planner main.cpp ui.cpp search.cpp graph.cpp ds.cpp dijkstra.cpp route_extra.cpp
./planner            # interactive menu
./planner --test     # automated tests (last lines must say "Failed: 0")
```
or simply `make` and `make test`. Run the program from the folder that contains
`cities.txt` and `links.txt`. Use a UTF-8 terminal; set `USE_COLOR` to 0 in `ui.h` if
colours or box symbols look wrong.

## Files and owners
| File | Contents | Owner |
|---|---|---|
| `common.h` | Shared constants and structs (frozen) | Member 1 |
| `graph.h / graph.cpp` | Graph, adjacency lists, file loading, printing, `freeGraph` | Member 1 |
| `route_extra.h / route_extra.cpp` | Route through a required city (`routeVia`) | Member 1 |
| `cities.txt`, `links.txt` | The 10 cities and the road/rail/air links | Member 1 |
| `ds.h / ds.cpp` | MinHeap, Stack, circular Queue | Member 2 |
| `dijkstra.h / dijkstra.cpp` | Dijkstra, `dijkstraAll`, top-3 routes | Member 2 |
| `search.h / search.cpp` | BFS, DFS, comparison, recommendation, reachable-within | Member 3 |
| `ui.h / ui.cpp` | Banner, menus, input checking, tables, colours | Member 3 |
| `main.cpp` | Menu loop and the automated test mode | Member 3 |

## Data file formats
- `cities.txt`: one city name per line (no spaces).
- `links.txt`: `CityA CityB mode distance time cost` where mode is 0 road, 1 rail, 2 air;
  distance in km, time in minutes, cost in rupees. Each line creates a two-way link.

## Features
Best route by distance, time or cost, with a road / rail / air / any filter; comparison of
all options with a recommendation; top 3 routes; route through a required city; cities
reachable within a distance, time or cost limit.
