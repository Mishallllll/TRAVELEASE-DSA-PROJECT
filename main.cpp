// main.cpp
// Program loop (menu handlers) and the automated test mode.
// Owner: Member 3.
//
// Run normally:        ./planner
// Run only the tests:  ./planner --test

#include <iostream>
#include <cstring>
#include "common.h"
#include "graph.h"
#include "ds.h"
#include "dijkstra.h"
#include "route_extra.h"
#include "search.h"
#include "ui.h"

using std::cout;

// ===============================================================
// Menu handlers - each one asks for its inputs, calls an algorithm, prints the answer
// ===============================================================

static void handleFindBestRoute(Graph& graph) {
    clearScreen();
    printSectionHeader("FIND THE BEST ROUTE");
    int startCity = selectCity(graph, "Start city number: ");
    int destCity = selectCity(graph, "Destination city number: ");
    if (startCity == destCity) {
        cout << RED << "\n  Start and destination must be different cities.\n" << RESET;
        return;
    }
    int optimizeBy = selectOptimizeBy();
    int transportMode = selectTransportMode();

    RouteResult result = dijkstra(graph, startCity, destCity, optimizeBy, transportMode);
    printRouteCard(graph, result);
}

static void handleCompareAllOptions(Graph& graph) {
    clearScreen();
    printSectionHeader("COMPARE ALL OPTIONS");
    int startCity = selectCity(graph, "Start city number: ");
    int destCity = selectCity(graph, "Destination city number: ");
    if (startCity == destCity) {
        cout << RED << "\n  Start and destination must be different cities.\n" << RESET;
        return;
    }
    cout << "\n  The road, rail and air rows are optimised for your choice.";
    int optimizeBy = selectOptimizeBy();

    RouteResult results[CMP_COUNT];
    compareRoutes(graph, startCity, destCity, optimizeBy, results);

    cout << GREEN << "\n  Trip: " << graph.cities[startCity].name << " → " << graph.cities[destCity].name << RESET << '\n';
    printComparisonTable(graph, results, CMP_COUNT);
    printRecommendation(results);
}

static void handleTopThreeRoutes(Graph& graph) {
    clearScreen();
    printSectionHeader("TOP 3 ROUTES");
    int startCity = selectCity(graph, "Start city number: ");
    int destCity = selectCity(graph, "Destination city number: ");
    if (startCity == destCity) {
        cout << RED << "\n  Start and destination must be different cities.\n" << RESET;
        return;
    }
    int optimizeBy = selectOptimizeBy();
    int transportMode = selectTransportMode();

    RouteResult bestRoutes[3];
    for (int i = 0; i < 3; i++) bestRoutes[i].found = false;
    topRoutes(graph, startCity, destCity, optimizeBy, transportMode, bestRoutes);

    if (!bestRoutes[0].found) {
        printRouteCard(graph, bestRoutes[0]);
        return;
    }
    for (int i = 0; i < 3; i++) {
        if (bestRoutes[i].found) {
            cout << YELLOW << "\n  Route " << (i + 1) << (i == 0 ? " (best)" : "") << RESET;
            printRouteCard(graph, bestRoutes[i]);
        } else {
            cout << YELLOW << "\n  Route " << (i + 1) << ": no further alternative exists.\n" << RESET;
        }
    }
}

static void handleRouteThroughCity(Graph& graph) {
    clearScreen();
    printSectionHeader("ROUTE THROUGH A REQUIRED CITY");
    int startCity = selectCity(graph, "Start city number: ");
    int viaCity = selectCity(graph, "City you must pass through: ");
    int destCity = selectCity(graph, "Destination city number: ");
    if (startCity == destCity || startCity == viaCity || viaCity == destCity) {
        cout << RED << "\n  The three cities must all be different.\n" << RESET;
        return;
    }
    int optimizeBy = selectOptimizeBy();
    int transportMode = selectTransportMode();

    RouteResult result = routeVia(graph, startCity, viaCity, destCity, optimizeBy, transportMode);
    printRouteCard(graph, result);
}

static void handleReachableCities(Graph& graph) {
    clearScreen();
    printSectionHeader("CITIES REACHABLE WITHIN A LIMIT");
    int startCity = selectCity(graph, "Start city number: ");
    int optimizeBy = selectOptimizeBy();
    int transportMode = selectTransportMode();

    const char* questionText = "Maximum cost in Rs: ";
    if (optimizeBy == GOAL_DIST) questionText = "Maximum distance in km: ";
    if (optimizeBy == GOAL_TIME) questionText = "Maximum time in minutes: ";
    int maxAllowedValue = readInt(questionText, 0, 1000000);

    reachableWithin(graph, startCity, optimizeBy, transportMode, maxAllowedValue);
}

// ===============================================================
// Test mode
// ===============================================================

static int testsPassed = 0;
static int testsFailed = 0;

// Prints PASS or FAIL for one test and keeps the totals.
static void reportTest(const char* testName, bool passed) {
    if (passed) {
        testsPassed++;
        cout << "  " << GREEN << "[PASS]" << RESET << ' ' << testName << '\n';
    } else {
        testsFailed++;
        cout << "  " << RED << "[FAIL]" << RESET << ' ' << testName << '\n';
    }
}

// Two routes are the same if they visit the same cities in the same order.
static bool haveSamePath(const RouteResult& routeA, const RouteResult& routeB) {
    if (routeA.pathLen != routeB.pathLen) return false;
    for (int i = 0; i < routeA.pathLen; i++) {
        if (routeA.path[i] != routeB.path[i]) return false;
    }
    return true;
}

static void testHeap() {
    cout << "\nMinHeap\n";
    MinHeap heap;
    initHeap(heap);
    reportTest("new heap is empty", heapEmpty(heap));

    int keys[5] = {50, 20, 40, 10, 30};
    for (int i = 0; i < 5; i++) heapInsert(heap, i, keys[i]);

    HeapNode firstNode = heapExtractMin(heap);
    reportTest("smallest key comes out first (key 10, city 3)", firstNode.key == 10 && firstNode.city == 3);

    int expectedKeys[4] = {20, 30, 40, 50};
    bool inAscendingOrder = true;
    for (int i = 0; i < 4; i++) {
        HeapNode node = heapExtractMin(heap);
        if (node.key != expectedKeys[i]) inAscendingOrder = false;
    }
    reportTest("remaining keys come out in ascending order", inAscendingOrder);
    reportTest("heap is empty after extracting everything", heapEmpty(heap));
}

static void testStack() {
    cout << "\nStack\n";
    Stack stack;
    initStack(stack);
    reportTest("new stack is empty", stackEmpty(stack));

    push(stack, 1);
    push(stack, 2);
    push(stack, 3);
    reportTest("not empty after pushes", !stackEmpty(stack));

    bool lastInFirstOut = (pop(stack) == 3) && (pop(stack) == 2) && (pop(stack) == 1);
    reportTest("pops values in reverse order (LIFO)", lastInFirstOut);
    reportTest("empty again after popping everything", stackEmpty(stack));
}

static void testQueue() {
    cout << "\nCircular Queue\n";
    Queue queue;
    initQueue(queue);
    reportTest("new queue is empty", queueEmpty(queue));

    // fill the queue completely: 0 .. MAX_CITIES-1
    for (int i = 0; i < MAX_CITIES; i++) enqueue(queue, i);

    // remove 5, then add 5 more so the rear index wraps around to the start of the array
    bool orderIsCorrect = true;
    for (int i = 0; i < 5; i++) {
        if (dequeue(queue) != i) orderIsCorrect = false;
    }
    for (int i = 0; i < 5; i++) enqueue(queue, 100 + i);

    // everything must still come out in the order it went in (FIFO)
    for (int i = 5; i < MAX_CITIES; i++) {
        if (dequeue(queue) != i) orderIsCorrect = false;
    }
    for (int i = 0; i < 5; i++) {
        if (dequeue(queue) != 100 + i) orderIsCorrect = false;
    }
    reportTest("keeps first-in-first-out order after wrapping around", orderIsCorrect);
    reportTest("empty after dequeuing everything", queueEmpty(queue));
}

// Tests that use the loaded graph. Each test covers every city pair (or triple).
static void testRouting(Graph& graph) {
    cout << "\nRouting (all city pairs)\n";

    bool reachabilityAgrees = true;   // Dijkstra, BFS and DFS agree on whether a route exists
    bool costIsBest = true;           // Dijkstra cost <= BFS cost and DFS cost
    bool distanceIsBest = true;       // Dijkstra distance <= BFS distance and DFS distance
    bool bfsHasFewestStops = true;    // BFS never uses more cities than Dijkstra or DFS
    bool endpointsCorrect = true;     // every path starts at startCity and ends at destCity
    bool modeFilterWorks = true;      // road/rail/air-only routes use only that mode
    bool singleModeNotCheaper = true; // a single-mode route is never cheaper than the best any-mode route
    bool dijkstraAllMatches = true;   // dijkstraAll agrees with dijkstra on cost
    bool topRoutesCorrect = true;     // top-3: first is the best, others are different and not better
    int pairsChecked = 0;

    for (int startCity = 0; startCity < graph.count; startCity++) {
        for (int destCity = 0; destCity < graph.count; destCity++) {
            if (startCity == destCity) continue;
            pairsChecked++;

            RouteResult cheapestRoute = dijkstra(graph, startCity, destCity, GOAL_COST, MODE_ANY);
            RouteResult shortestRoute = dijkstra(graph, startCity, destCity, GOAL_DIST, MODE_ANY);
            RouteResult bfsResult = bfsRoute(graph, startCity, destCity, MODE_ANY);
            RouteResult dfsResult = dfsRoute(graph, startCity, destCity, MODE_ANY);

            if (cheapestRoute.found != bfsResult.found || cheapestRoute.found != dfsResult.found ||
                cheapestRoute.found != shortestRoute.found) {
                reachabilityAgrees = false;
            }

            if (cheapestRoute.found && bfsResult.found && dfsResult.found) {
                if (cheapestRoute.totalCost > bfsResult.totalCost || cheapestRoute.totalCost > dfsResult.totalCost) {
                    costIsBest = false;
                }
                if (shortestRoute.totalDist > bfsResult.totalDist || shortestRoute.totalDist > dfsResult.totalDist) {
                    distanceIsBest = false;
                }
                if (bfsResult.pathLen > cheapestRoute.pathLen || bfsResult.pathLen > dfsResult.pathLen) {
                    bfsHasFewestStops = false;
                }
                if (cheapestRoute.path[0] != startCity || cheapestRoute.path[cheapestRoute.pathLen - 1] != destCity) {
                    endpointsCorrect = false;
                }
                if (bfsResult.path[0] != startCity || bfsResult.path[bfsResult.pathLen - 1] != destCity) {
                    endpointsCorrect = false;
                }
                if (dfsResult.path[0] != startCity || dfsResult.path[dfsResult.pathLen - 1] != destCity) {
                    endpointsCorrect = false;
                }
            }

            // mode filter: road, rail and air
            for (int transportMode = MODE_ROAD; transportMode <= MODE_AIR; transportMode++) {
                RouteResult singleModeRoute = dijkstra(graph, startCity, destCity, GOAL_COST, transportMode);
                if (!singleModeRoute.found) continue;
                for (int i = 1; i < singleModeRoute.pathLen; i++) {
                    if (singleModeRoute.jumpMode[i] != transportMode) modeFilterWorks = false;
                }
                if (cheapestRoute.found && singleModeRoute.totalCost < cheapestRoute.totalCost) {
                    singleModeNotCheaper = false;
                }
            }

            // dijkstraAll must agree with the single-destination version
            int bestCostToCity[MAX_CITIES];
            dijkstraAll(graph, startCity, GOAL_COST, MODE_ANY, bestCostToCity);
            if (cheapestRoute.found && bestCostToCity[destCity] != cheapestRoute.totalCost) dijkstraAllMatches = false;
            if (!cheapestRoute.found && bestCostToCity[destCity] != INFINITY_VALUE) dijkstraAllMatches = false;

            // top 3 routes
            RouteResult bestRoutes[3];
            for (int i = 0; i < 3; i++) bestRoutes[i].found = false;
            topRoutes(graph, startCity, destCity, GOAL_COST, MODE_ANY, bestRoutes);
            if (cheapestRoute.found) {
                if (!bestRoutes[0].found || bestRoutes[0].totalCost != cheapestRoute.totalCost) topRoutesCorrect = false;
                for (int i = 1; i < 3; i++) {
                    if (!bestRoutes[i].found) continue;
                    if (bestRoutes[i].totalCost < bestRoutes[0].totalCost) topRoutesCorrect = false;
                    if (haveSamePath(bestRoutes[i], bestRoutes[0])) topRoutesCorrect = false;
                }
            }
        }
    }

    cout << "  (" << pairsChecked << " city pairs checked)\n";
    reportTest("Dijkstra, BFS and DFS agree on whether a route exists", reachabilityAgrees);
    reportTest("Dijkstra's cost is never worse than BFS or DFS", costIsBest);
    reportTest("Dijkstra's distance is never worse than BFS or DFS", distanceIsBest);
    reportTest("BFS never uses more cities than Dijkstra or DFS", bfsHasFewestStops);
    reportTest("every route starts at the start city and ends at the destination", endpointsCorrect);
    reportTest("road / rail / air only routes use only that mode", modeFilterWorks);
    reportTest("a single-mode route is never cheaper than the best any-mode route", singleModeNotCheaper);
    reportTest("dijkstraAll matches dijkstra for every destination", dijkstraAllMatches);
    reportTest("top routes: first is best, others are different and not better", topRoutesCorrect);

    // route through a city
    cout << "\nRoute through a city (all city triples)\n";
    bool viaCostIsSumOfParts = true;   // cost of via route = cost of the two parts
    bool viaCityIsOnPath = true;       // the via city is on the path
    bool viaNotCheaperThanDirect = true; // via route is never cheaper than the direct best route
    bool noRouteWhenPartMissing = true;  // if a part has no route, the whole thing has none
    bool tooLongRefused = true;          // a via route that cannot fit in MAX_CITIES slots is refused
    int triplesChecked = 0;

    for (int startCity = 0; startCity < graph.count; startCity++) {
        for (int viaCity = 0; viaCity < graph.count; viaCity++) {
            for (int destCity = 0; destCity < graph.count; destCity++) {
                if (startCity == viaCity || viaCity == destCity || startCity == destCity) continue;
                triplesChecked++;

                RouteResult firstPart = dijkstra(graph, startCity, viaCity, GOAL_COST, MODE_ANY);
                RouteResult secondPart = dijkstra(graph, viaCity, destCity, GOAL_COST, MODE_ANY);
                RouteResult directRoute = dijkstra(graph, startCity, destCity, GOAL_COST, MODE_ANY);
                RouteResult viaRoute = routeVia(graph, startCity, viaCity, destCity, GOAL_COST, MODE_ANY);

                if (firstPart.found && secondPart.found) {
                    // The joined path has to fit in the MAX_CITIES slots of a RouteResult.
                    // If it is too long, routeVia must refuse (found = false) instead of overflowing.
                    int joinedLength = firstPart.pathLen + secondPart.pathLen - 1;
                    if (joinedLength > MAX_CITIES) {
                        if (viaRoute.found) tooLongRefused = false;
                        continue;
                    }
                    if (!viaRoute.found) { viaCostIsSumOfParts = false; continue; }
                    if (viaRoute.totalCost != firstPart.totalCost + secondPart.totalCost) viaCostIsSumOfParts = false;
                    if (viaRoute.path[0] != startCity || viaRoute.path[viaRoute.pathLen - 1] != destCity) {
                        viaCostIsSumOfParts = false;
                    }
                    bool foundViaCity = false;
                    for (int i = 0; i < viaRoute.pathLen; i++) {
                        if (viaRoute.path[i] == viaCity) foundViaCity = true;
                    }
                    if (!foundViaCity) viaCityIsOnPath = false;
                    if (directRoute.found && viaRoute.totalCost < directRoute.totalCost) viaNotCheaperThanDirect = false;
                } else {
                    if (viaRoute.found) noRouteWhenPartMissing = false;
                }
            }
        }
    }

    cout << "  (" << triplesChecked << " triples checked)\n";
    reportTest("via route cost = cost of the two parts added together (when it fits)", viaCostIsSumOfParts);
    reportTest("via city is on the route", viaCityIsOnPath);
    reportTest("via route is never cheaper than the direct best route", viaNotCheaperThanDirect);
    reportTest("no route if either part has no route", noRouteWhenPartMissing);
    reportTest("a via route longer than MAX_CITIES is refused safely", tooLongRefused);
}

// Runs every test and returns the number of failures.
static int runTests(Graph& graph) {
    testsPassed = 0;
    testsFailed = 0;

    cout << "\n========== TEST MODE ==========\n";
    testHeap();
    testStack();
    testQueue();
    testRouting(graph);

    cout << "\n===============================\n";
    cout << "Passed: " << testsPassed << "   Failed: " << testsFailed << '\n';
    cout << "===============================\n";
    return testsFailed;
}

// ===============================================================
// main
// ===============================================================
int main(int argc, char* argv[]) {
    Graph graph;
    initGraph(graph);

    if (!loadCities(graph, "cities.txt") || !loadLinks(graph, "links.txt")) {
        cout << "Could not load cities.txt and links.txt. Put them next to the program.\n";
        freeGraph(graph);
        return 1;
    }

    // "./planner --test" runs the tests and exits
    if (argc > 1 && strcmp(argv[1], "--test") == 0) {
        int failureCount = runTests(graph);
        freeGraph(graph);
        return failureCount == 0 ? 0 : 1;
    }

    clearScreen();
    printBanner();
    cout << GREEN << "\n  Network loaded: " << graph.count << " cities ready!\n" << RESET;
    waitForEnter();

    bool programIsRunning = true;
    while (programIsRunning) {
        clearScreen();
        printBanner();
        printMainMenu();
        int menuChoice = readInt("Enter your choice: ", 0, 7);

        switch (menuChoice) {
            case 1: handleFindBestRoute(graph);      break;
            case 2: handleCompareAllOptions(graph);  break;
            case 3: handleTopThreeRoutes(graph);     break;
            case 4: handleRouteThroughCity(graph);   break;
            case 5: handleReachableCities(graph);    break;
            case 6:
                clearScreen();
                printSectionHeader("TRANSPORT NETWORK");
                cout << '\n';
                printGraph(graph);
                break;
            case 7:
                clearScreen();
                runTests(graph);
                break;
            case 0: programIsRunning = false;        break;
        }
        if (programIsRunning) waitForEnter();
    }

    freeGraph(graph);
    clearScreen();
    cout << CYAN << "\n  Thank you for using TravelEase!\n" << RESET;
    cout << YELLOW << "  Safe travels!\n\n" << RESET;
    return 0;
}
