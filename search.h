// search.h
// BFS, DFS, the comparison of all options, the recommendation
// and the "reachable within a limit" feature.
// Owner: Member 3.

#ifndef SEARCH_H
#define SEARCH_H

#include "common.h"

// Rows of the results[] array filled by compareRoutes()
#define CMP_CHEAPEST 0      // Dijkstra, optimised for cost,     any mode
#define CMP_FASTEST  1      // Dijkstra, optimised for time,     any mode
#define CMP_SHORTEST 2      // Dijkstra, optimised for distance, any mode
#define CMP_ROAD     3      // Dijkstra, user's choice, road only
#define CMP_RAIL     4      // Dijkstra, user's choice, rail only
#define CMP_AIR      5      // Dijkstra, user's choice, air only
#define CMP_BFS      6      // fewest city stops (ignores weights)
#define CMP_DFS      7      // first route DFS finds (not guaranteed best)
#define CMP_COUNT    8

// Route with the fewest cities, found with a circular Queue
RouteResult bfsRoute(Graph& graph, int startCity, int destCity, int transportMode);

// Any valid route, found with a Stack (not guaranteed to be the best one)
RouteResult dfsRoute(Graph& graph, int startCity, int destCity, int transportMode);

// Fills results[0 .. CMP_COUNT-1]. optimizeBy is used for the road / rail / air rows.
void compareRoutes(Graph& graph, int startCity, int destCity, int optimizeBy, RouteResult results[]);

// Prints the cheapest, fastest and best-balanced option plus a one-line suggestion
void printRecommendation(const RouteResult results[]);

// Prints every city whose best value of optimizeBy from startCity is <= maxAllowedValue
void reachableWithin(Graph& graph, int startCity, int optimizeBy, int transportMode, int maxAllowedValue);

// Text label for one row of the comparison table
const char* getComparisonLabel(int rowIndex);

#endif
