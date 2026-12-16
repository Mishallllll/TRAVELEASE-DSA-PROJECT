// route_extra.cpp
// Route through a required city (implements route_extra.h).

#include "route_extra.h"
#include "dijkstra.h"

// Returns a "no route" result with every field initialised.
static RouteResult emptyResult() {
    RouteResult result;
    result.found = false;
    result.pathLen = 0;
    result.totalDist = 0;
    result.totalTime = 0;
    result.totalCost = 0;
    result.nodesExplored = 0;
    for (int i = 0; i < MAX_CITIES; i++) {
        result.path[i] = -1;
        result.jumpMode[i] = MODE_ANY;
    }
    return result;
}

// Finds the best route from startCity to destCity that passes through viaCity.
RouteResult routeVia(Graph &graph, int startCity, int viaCity, int destCity, int optimizeBy, int transportMode) {
    RouteResult result = emptyResult();

    // destCity = -1 means "run to completion" in dijkstra, so reject bad indexes here.
    if (startCity < 0 || startCity >= graph.count || viaCity < 0 || viaCity >= graph.count
        || destCity < 0 || destCity >= graph.count) {
        return result;
    }

    RouteResult firstPart = dijkstra(graph, startCity, viaCity, optimizeBy, transportMode);
    RouteResult secondPart = dijkstra(graph, viaCity, destCity, optimizeBy, transportMode);
    if (!firstPart.found || !secondPart.found) {
        return result;
    }

    // viaCity ends the first path and starts the second, so count it once.
    int joinedLength = firstPart.pathLen + secondPart.pathLen - 1;

    // The two parts may share cities (for example, going into viaCity and back out),
    // so the joined path can exceed the MAX_CITIES slots. It cannot be stored in
    // RouteResult, so report "not found" instead of writing past the arrays.
    if (joinedLength > MAX_CITIES) {
        return result;
    }

    for (int i = 0; i < firstPart.pathLen; i++) {
        result.path[i] = firstPart.path[i];
        result.jumpMode[i] = firstPart.jumpMode[i];
    }
    for (int i = 1; i < secondPart.pathLen; i++) {
        result.path[firstPart.pathLen + i - 1] = secondPart.path[i];
        result.jumpMode[firstPart.pathLen + i - 1] = secondPart.jumpMode[i];
    }
    result.jumpMode[0] = MODE_ANY;

    result.found = true;
    result.pathLen = joinedLength;
    result.totalDist = firstPart.totalDist + secondPart.totalDist;
    result.totalTime = firstPart.totalTime + secondPart.totalTime;
    result.totalCost = firstPart.totalCost + secondPart.totalCost;
    result.nodesExplored = firstPart.nodesExplored + secondPart.nodesExplored;

    // A transfer at viaCity exists only if both parts actually travel somewhere.
    if (firstPart.pathLen > 1 && secondPart.pathLen > 1
        && firstPart.jumpMode[firstPart.pathLen - 1] != secondPart.jumpMode[1]) {
        result.totalTime += TRANSFER_PENALTY;
    }
    return result;
}