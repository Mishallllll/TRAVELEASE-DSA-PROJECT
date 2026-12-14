#include "route_extra.h"
#include <iostream>

using namespace std;

RouteResult routeVia(Graph &graph, int startCity, int viaCity, int destCity, int optimizeBy, int transportMode) {
    (void)graph;
    (void)startCity;
    (void)viaCity;
    (void)destCity;
    (void)optimizeBy;
    (void)transportMode;

    RouteResult res;
    res.found = false;
    res.pathLen = 0;
    res.totalDist = 0;
    res.totalTime = 0;
    res.totalCost = 0;
    res.nodesExplored = 0;
    for (int i = 0; i < MAX_CITIES; i++) {
        res.path[i] = -1;
        res.jumpMode[i] = MODE_ANY;
    }
    return res;
}