// dijkstra.h
// Dijkstra's algorithm and the top-3 alternative routes.
// Owner: Member 2.
//
// optimizeBy is GOAL_DIST, GOAL_TIME or GOAL_COST.
// transportMode is MODE_ANY, MODE_ROAD, MODE_RAIL or MODE_AIR.

#ifndef DIJKSTRA_H
#define DIJKSTRA_H

#include "common.h"

// destCity = -1 means "run to completion" (no early stop)
RouteResult dijkstra(Graph& graph, int startCity, int destCity, int optimizeBy, int transportMode);

// bestValueOut[i] = best value of optimizeBy from startCity to city i (INFINITY_VALUE if unreachable)
void dijkstraAll(Graph& graph, int startCity, int optimizeBy, int transportMode, int bestValueOut[]);

// bestRoutesOut[0] = best route, [1] and [2] = alternatives (found = false if there are fewer)
void topRoutes(Graph& graph, int startCity, int destCity, int optimizeBy, int transportMode, RouteResult bestRoutesOut[3]);

#endif
