// search.cpp
// BFS (circular Queue), DFS (Stack), comparison, recommendation, reachable-within.
// Owner: Member 3.

#include <iostream>
#include <iomanip>
#include <cstddef>
#include "search.h"
#include "ds.h"
#include "dijkstra.h"
#include "ui.h"

using std::cout;
using std::left;
using std::right;
using std::setw;

// ---------------------------------------------------------------
// Small helpers (private to this file)
// ---------------------------------------------------------------

// Puts a RouteResult into its "nothing found" state.
static void clearRouteResult(RouteResult& result) {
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
}

// Can this edge be used for the chosen transport mode?
static bool canUseEdge(const Edge* edge, int transportMode) {
    if (edge->blocked) return false;
    if (transportMode != MODE_ANY && edge->mode != transportMode) return false;
    return true;
}

// Looks at the top of the stack without removing it.
static int peekTopOfStack(Stack& stack) {
    int topValue = pop(stack);
    push(stack, topValue);
    return topValue;
}

// Follows parentCity[] backwards from destCity, reverses it, and adds up
// distance, time and cost using the edge that was used to reach each city.
// Adds TRANSFER_PENALTY to the time whenever the mode changes.
static void buildRouteFromParents(int destCity, const int parentCity[], Edge* const parentEdge[], RouteResult& result) {
    int reversedPath[MAX_CITIES];
    int pathLength = 0;

    int currentCity = destCity;
    while (currentCity != -1 && pathLength < MAX_CITIES) {
        reversedPath[pathLength] = currentCity;
        pathLength++;
        currentCity = parentCity[currentCity];
    }

    result.pathLen = pathLength;
    for (int i = 0; i < pathLength; i++) {
        result.path[i] = reversedPath[pathLength - 1 - i];
    }

    result.jumpMode[0] = MODE_ANY;
    for (int i = 1; i < pathLength; i++) {
        const Edge* edgeUsed = parentEdge[result.path[i]];
        result.jumpMode[i] = edgeUsed->mode;
        result.totalDist += edgeUsed->dist;
        result.totalTime += edgeUsed->time;
        result.totalCost += edgeUsed->cost;
        if (i >= 2 && result.jumpMode[i] != result.jumpMode[i - 1]) {
            result.totalTime += TRANSFER_PENALTY;
        }
    }
    result.found = true;
}

// ---------------------------------------------------------------
// BFS - fewest stops, uses the circular Queue
// ---------------------------------------------------------------
RouteResult bfsRoute(Graph& graph, int startCity, int destCity, int transportMode) {
    RouteResult result;
    clearRouteResult(result);
    if (startCity < 0 || startCity >= graph.count || destCity < 0 || destCity >= graph.count) return result;

    bool visited[MAX_CITIES];
    int parentCity[MAX_CITIES];
    Edge* parentEdge[MAX_CITIES];
    for (int i = 0; i < MAX_CITIES; i++) {
        visited[i] = false;
        parentCity[i] = -1;
        parentEdge[i] = NULL;
    }

    Queue cityQueue;
    initQueue(cityQueue);
    visited[startCity] = true;       // a city is marked when it enters the queue,
    enqueue(cityQueue, startCity);   // so each city is queued at most once

    while (!queueEmpty(cityQueue)) {
        int currentCity = dequeue(cityQueue);
        result.nodesExplored++;
        if (currentCity == destCity) break;

        for (Edge* edge = graph.cities[currentCity].head; edge != NULL; edge = edge->next) {
            if (!canUseEdge(edge, transportMode)) continue;
            int neighbourCity = edge->dest;
            if (!visited[neighbourCity]) {
                visited[neighbourCity] = true;
                parentCity[neighbourCity] = currentCity;
                parentEdge[neighbourCity] = edge;
                enqueue(cityQueue, neighbourCity);
            }
        }
    }

    if (visited[destCity]) {
        buildRouteFromParents(destCity, parentCity, parentEdge, result);
    }
    return result;
}

// ---------------------------------------------------------------
// DFS - any valid route, uses the Stack
// ---------------------------------------------------------------
RouteResult dfsRoute(Graph& graph, int startCity, int destCity, int transportMode) {
    RouteResult result;
    clearRouteResult(result);
    if (startCity < 0 || startCity >= graph.count || destCity < 0 || destCity >= graph.count) return result;

    bool visited[MAX_CITIES];
    int parentCity[MAX_CITIES];
    Edge* parentEdge[MAX_CITIES];
    Edge* nextEdgeToTry[MAX_CITIES];   // next edge still to try for each city
    for (int i = 0; i < MAX_CITIES; i++) {
        visited[i] = false;
        parentCity[i] = -1;
        parentEdge[i] = NULL;
        nextEdgeToTry[i] = NULL;
    }
    for (int i = 0; i < graph.count; i++) {
        nextEdgeToTry[i] = graph.cities[i].head;
    }

    Stack cityStack;
    initStack(cityStack);
    visited[startCity] = true;
    push(cityStack, startCity);
    result.nodesExplored = 1;

    while (!stackEmpty(cityStack)) {
        int currentCity = peekTopOfStack(cityStack);
        if (currentCity == destCity) break;

        // find the next unvisited neighbour that we are allowed to use
        Edge* edge = nextEdgeToTry[currentCity];
        while (edge != NULL && (!canUseEdge(edge, transportMode) || visited[edge->dest])) {
            edge = edge->next;
        }

        if (edge == NULL) {
            pop(cityStack);            // dead end: go back
        } else {
            nextEdgeToTry[currentCity] = edge->next;
            int neighbourCity = edge->dest;
            visited[neighbourCity] = true;
            parentCity[neighbourCity] = currentCity;
            parentEdge[neighbourCity] = edge;
            push(cityStack, neighbourCity);
            result.nodesExplored++;
        }
    }

    if (visited[destCity]) {
        buildRouteFromParents(destCity, parentCity, parentEdge, result);
    }
    return result;
}

// ---------------------------------------------------------------
// Comparison of all options
// ---------------------------------------------------------------
const char* getComparisonLabel(int rowIndex) {
    switch (rowIndex) {
        case CMP_CHEAPEST: return "Cheapest (any)";
        case CMP_FASTEST:  return "Fastest (any)";
        case CMP_SHORTEST: return "Shortest (any)";
        case CMP_ROAD:     return "Road only";
        case CMP_RAIL:     return "Rail only";
        case CMP_AIR:      return "Air only";
        case CMP_BFS:      return "Fewest stops (BFS)";
        case CMP_DFS:      return "First found (DFS)";
    }
    return "?";
}

void compareRoutes(Graph& graph, int startCity, int destCity, int optimizeBy, RouteResult results[]) {
    results[CMP_CHEAPEST] = dijkstra(graph, startCity, destCity, GOAL_COST, MODE_ANY);
    results[CMP_FASTEST]  = dijkstra(graph, startCity, destCity, GOAL_TIME, MODE_ANY);
    results[CMP_SHORTEST] = dijkstra(graph, startCity, destCity, GOAL_DIST, MODE_ANY);
    results[CMP_ROAD]     = dijkstra(graph, startCity, destCity, optimizeBy, MODE_ROAD);
    results[CMP_RAIL]     = dijkstra(graph, startCity, destCity, optimizeBy, MODE_RAIL);
    results[CMP_AIR]      = dijkstra(graph, startCity, destCity, optimizeBy, MODE_AIR);
    results[CMP_BFS]      = bfsRoute(graph, startCity, destCity, MODE_ANY);
    results[CMP_DFS]      = dfsRoute(graph, startCity, destCity, MODE_ANY);
}

// ---------------------------------------------------------------
// Recommendation (looks only at the Dijkstra rows, 0 .. CMP_BFS-1)
// ---------------------------------------------------------------
void printRecommendation(const RouteResult results[]) {
    int cheapestRow = -1;
    int fastestRow = -1;
    int balancedRow = -1;
    int largestTime = 1;
    int largestCost = 1;

    // pass 1: find the cheapest row, the fastest row and the largest time and cost
    for (int row = 0; row < CMP_BFS; row++) {
        if (!results[row].found) continue;
        if (results[row].totalTime > largestTime) largestTime = results[row].totalTime;
        if (results[row].totalCost > largestCost) largestCost = results[row].totalCost;
        if (cheapestRow == -1 || results[row].totalCost < results[cheapestRow].totalCost) cheapestRow = row;
        if (fastestRow == -1 || results[row].totalTime < results[fastestRow].totalTime) fastestRow = row;
    }

    if (cheapestRow == -1) {
        cout << ORANGE << "\n  No route is available for this trip.\n" << RESET;
        return;
    }

    // pass 2: best balanced = lowest (time share + cost share), each as a % of the largest value
    int lowestBalanceScore = 0;
    for (int row = 0; row < CMP_BFS; row++) {
        if (!results[row].found) continue;
        int balanceScore = results[row].totalTime * 100 / largestTime + results[row].totalCost * 100 / largestCost;
        if (balancedRow == -1 || balanceScore < lowestBalanceScore) {
            balancedRow = row;
            lowestBalanceScore = balanceScore;
        }
    }

    char timeText[40];
    char costText[40];

    cout << CYAN << "\n  ─── Recommendation ───────────────────────────\n" << RESET;

    formatCost(results[cheapestRow].totalCost, costText);
    cout << "  " << BRIGHT_GREEN << "Cheapest" << RESET << " : " << left << setw(16) << getComparisonLabel(cheapestRow) << right
         << " (" << costText << ")\n";

    formatTime(results[fastestRow].totalTime, timeText);
    cout << "  " << BRIGHT_YELLOW << "Fastest " << RESET << " : " << left << setw(16) << getComparisonLabel(fastestRow) << right
         << " (" << timeText << ")\n";

    formatTime(results[balancedRow].totalTime, timeText);
    formatCost(results[balancedRow].totalCost, costText);
    cout << "  " << WHITE << "Balanced" << RESET << " : " << left << setw(16) << getComparisonLabel(balancedRow) << right
         << " (" << timeText << ", " << costText << ")\n";

    bool sameOption = (cheapestRow == fastestRow) ||
                      (results[cheapestRow].totalCost == results[fastestRow].totalCost &&
                       results[cheapestRow].totalTime == results[fastestRow].totalTime);
    if (sameOption) {
        cout << GREEN << "  Suggestion: \"" << getComparisonLabel(cheapestRow) << "\" is both the cheapest and the fastest choice.\n" << RESET;
    } else {
        cout << GREEN << "  Suggestion: take \"" << getComparisonLabel(cheapestRow) << "\" to save money, or \""
             << getComparisonLabel(fastestRow) << "\" if time matters more.\n" << RESET;
    }
}

// ---------------------------------------------------------------
// Cities reachable within a limit (one full Dijkstra run)
// ---------------------------------------------------------------
void reachableWithin(Graph& graph, int startCity, int optimizeBy, int transportMode, int maxAllowedValue) {
    int bestValueToCity[MAX_CITIES];
    dijkstraAll(graph, startCity, optimizeBy, transportMode, bestValueToCity);

    // collect the reachable cities
    int reachableCities[MAX_CITIES];
    int reachableCount = 0;
    for (int city = 0; city < graph.count; city++) {
        if (city != startCity && bestValueToCity[city] < INFINITY_VALUE && bestValueToCity[city] <= maxAllowedValue) {
            reachableCities[reachableCount] = city;
            reachableCount++;
        }
    }

    // selection sort by bestValueToCity (smallest first)
    for (int i = 0; i < reachableCount - 1; i++) {
        int smallestIndex = i;
        for (int j = i + 1; j < reachableCount; j++) {
            if (bestValueToCity[reachableCities[j]] < bestValueToCity[reachableCities[smallestIndex]]) {
                smallestIndex = j;
            }
        }
        int temp = reachableCities[i];
        reachableCities[i] = reachableCities[smallestIndex];
        reachableCities[smallestIndex] = temp;
    }

    char valueText[40];
    formatMeasurement(optimizeBy, maxAllowedValue, valueText);
    cout << GREEN << "\n  Cities reachable from " << graph.cities[startCity].name << " within " << valueText;
    if (transportMode != MODE_ANY) cout << " (" << modeName(transportMode) << " only)";
    cout << ":" << RESET << '\n';

    if (reachableCount == 0) {
        cout << "  None.\n";
        return;
    }
    for (int i = 0; i < reachableCount; i++) {
        formatMeasurement(optimizeBy, bestValueToCity[reachableCities[i]], valueText);
        cout << "  " << left << setw(20) << graph.cities[reachableCities[i]].name << right
             << ' ' << valueText << '\n';
    }
}
