# Build the Travel Route Planner:   make        (then ./planner)
# Run the automated tests:          make test
# Remove the program:               make clean

CXX      = g++
CXXFLAGS = -std=c++11 -Wall -Wextra
SOURCES  = main.cpp ui.cpp search.cpp graph.cpp ds.cpp dijkstra.cpp route_extra.cpp

planner: $(SOURCES) common.h ds.h graph.h dijkstra.h route_extra.h search.h ui.h
	$(CXX) $(CXXFLAGS) -o planner $(SOURCES)

test: planner
	./planner --test

clean:
	rm -f planner
