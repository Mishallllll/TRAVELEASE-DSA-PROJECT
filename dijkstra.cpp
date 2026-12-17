// dijkstra.cpp
// Implements Dijkstra's algorithm and top-3 alternative routes.
// Owner: Member 2.

#include "dijkstra.h"
#include <cstddef>
#include "ds.h"

// Stores the original blocked state of an edge temporarily.
struct BlockedEdgeRecord
{
    Edge* edge;
    bool wasBlocked;
    BlockedEdgeRecord* next;
};

// Initialises every field of a RouteResult.
static void initRouteResult(RouteResult& result)
{
    result.found = false;
    result.pathLen = 0;
    result.totalDist = 0;
    result.totalTime = 0;
    result.totalCost = 0;
    result.nodesExplored = 0;

    for (int i = 0; i < MAX_CITIES; i++)
    {
        result.path[i] = -1;
        result.jumpMode[i] = MODE_ANY;
    }
}

// Returns the selected weight of an edge.
static int getEdgeWeight(const Edge* edge, int optimizeBy)
{
    if (optimizeBy == GOAL_DIST)
    {
        return edge->dist;
    }

    if (optimizeBy == GOAL_TIME)
    {
        return edge->time;
    }

    if (optimizeBy == GOAL_COST)
    {
        return edge->cost;
    }

    return INFINITY_VALUE;
}

// Checks whether a transport mode is valid.
static bool validTransportMode(int transportMode)
{
    return transportMode == MODE_ANY ||
           transportMode == MODE_ROAD ||
           transportMode == MODE_RAIL ||
           transportMode == MODE_AIR;
}

// Runs Dijkstra and optionally fills all best values.
static RouteResult runDijkstra(
    Graph& graph,
    int startCity,
    int destCity,
    int optimizeBy,
    int transportMode,
    int bestValueOut[])
{
    RouteResult result;
    initRouteResult(result);

    int bestValue[MAX_CITIES];
    bool visited[MAX_CITIES];
    int parentCity[MAX_CITIES];
    Edge* parentEdge[MAX_CITIES];

    // Initialise all working arrays.
    for (int i = 0; i < MAX_CITIES; i++)
    {
        bestValue[i] = INFINITY_VALUE;
        visited[i] = false;
        parentCity[i] = -1;
        parentEdge[i] = NULL;

        if (bestValueOut != NULL)
        {
            bestValueOut[i] = INFINITY_VALUE;
        }
    }

    // Validate the graph and input parameters.
    if (graph.count < 1 || graph.count > MAX_CITIES ||
        startCity < 0 || startCity >= graph.count ||
        (destCity != -1 &&
         (destCity < 0 || destCity >= graph.count)) ||
        (optimizeBy != GOAL_DIST &&
         optimizeBy != GOAL_TIME &&
         optimizeBy != GOAL_COST) ||
        !validTransportMode(transportMode))
    {
        return result;
    }

    MinHeap heap;
    initHeap(heap);

    bestValue[startCity] = 0;
    heapInsert(heap, startCity, 0);

    // Main Dijkstra algorithm.
    while (!heapEmpty(heap))
    {
        HeapNode currentNode = heapExtractMin(heap);
        int currentCity = currentNode.city;

        if (currentCity < 0 || currentCity >= graph.count)
        {
            continue;
        }

        // Ignore duplicate entries in the heap.
        if (visited[currentCity])
        {
            continue;
        }

        visited[currentCity] = true;
        result.nodesExplored++;

        // Stop when the destination is reached.
        if (destCity != -1 && currentCity == destCity)
        {
            break;
        }

        Edge* edge = graph.cities[currentCity].head;

        while (edge != NULL)
        {
            int neighbourCity = edge->dest;

            // Ignore blocked edges.
            if (edge->blocked)
            {
                edge = edge->next;
                continue;
            }

            // Apply the requested transport filter.
            if (transportMode != MODE_ANY &&
                edge->mode != transportMode)
            {
                edge = edge->next;
                continue;
            }

            if (neighbourCity < 0 ||
                neighbourCity >= graph.count ||
                visited[neighbourCity])
            {
                edge = edge->next;
                continue;
            }

            int weight = getEdgeWeight(edge, optimizeBy);

            if (weight < 0 || weight >= INFINITY_VALUE)
            {
                edge = edge->next;
                continue;
            }

            if (bestValue[currentCity] <= INFINITY_VALUE - weight)
            {
                int newValue = bestValue[currentCity] + weight;

                if (newValue < bestValue[neighbourCity])
                {
                    bestValue[neighbourCity] = newValue;
                    parentCity[neighbourCity] = currentCity;
                    parentEdge[neighbourCity] = edge;

                    heapInsert(heap, neighbourCity, newValue);
                }
            }

            edge = edge->next;
        }
    }

    // Copy best values for dijkstraAll.
    if (bestValueOut != NULL)
    {
        for (int i = 0; i < MAX_CITIES; i++)
        {
            bestValueOut[i] = bestValue[i];
        }
    }

    // A destination is required to build a RouteResult.
    if (destCity == -1 || !visited[destCity])
    {
        return result;
    }

    // Follow parentCity backwards to reconstruct the path.
    int reversePath[MAX_CITIES];
    int reversePathLength = 0;
    int currentCity = destCity;

    while (currentCity != startCity)
    {
        if (currentCity < 0 ||
            currentCity >= graph.count ||
            reversePathLength >= MAX_CITIES - 1 ||
            parentCity[currentCity] == -1 ||
            parentEdge[currentCity] == NULL)
        {
            return result;
        }

        reversePath[reversePathLength] = currentCity;
        reversePathLength++;
        currentCity = parentCity[currentCity];
    }

    reversePath[reversePathLength] = startCity;
    reversePathLength++;

    // Reverse the path into the correct order.
    result.pathLen = reversePathLength;

    for (int i = 0; i < reversePathLength; i++)
    {
        result.path[i] = reversePath[reversePathLength - 1 - i];
    }

    // The starting city has no incoming transport mode.
    result.jumpMode[0] = MODE_ANY;

    // Calculate route totals.
    for (int i = 1; i < result.pathLen; i++)
    {
        int city = result.path[i];
        Edge* incomingEdge = parentEdge[city];

        if (incomingEdge == NULL)
        {
            initRouteResult(result);
            return result;
        }

        result.jumpMode[i] = incomingEdge->mode;
        result.totalDist += incomingEdge->dist;
        result.totalTime += incomingEdge->time;
        result.totalCost += incomingEdge->cost;

        // Add the transfer penalty when the mode changes.
        if (i >= 2 &&
            result.jumpMode[i] != result.jumpMode[i - 1])
        {
            result.totalTime += TRANSFER_PENALTY;
        }
    }

    result.found = true;
    return result;
}

// Returns the selected total value of a completed route.
static int getRouteValue(const RouteResult& route, int optimizeBy)
{
    if (optimizeBy == GOAL_DIST)
    {
        return route.totalDist;
    }

    if (optimizeBy == GOAL_TIME)
    {
        return route.totalTime;
    }

    return route.totalCost;
}

// Checks whether two routes have the same city sequence.
static bool sameCitySequence(
    const RouteResult& firstRoute,
    const RouteResult& secondRoute)
{
    if (firstRoute.pathLen != secondRoute.pathLen)
    {
        return false;
    }

    for (int i = 0; i < firstRoute.pathLen; i++)
    {
        if (firstRoute.path[i] != secondRoute.path[i])
        {
            return false;
        }
    }

    return true;
}

// Blocks every edge between two cities and remembers its old state.
static BlockedEdgeRecord* blockCityPair(
    Graph& graph,
    int firstCity,
    int secondCity)
{
    BlockedEdgeRecord* records = NULL;

    for (int direction = 0; direction < 2; direction++)
    {
        int fromCity = (direction == 0) ? firstCity : secondCity;
        int toCity = (direction == 0) ? secondCity : firstCity;

        Edge* edge = graph.cities[fromCity].head;

        while (edge != NULL)
        {
            if (edge->dest == toCity)
            {
                BlockedEdgeRecord* newRecord = new BlockedEdgeRecord;

                newRecord->edge = edge;
                newRecord->wasBlocked = edge->blocked;
                newRecord->next = records;
                records = newRecord;

                edge->blocked = true;
            }

            edge = edge->next;
        }
    }

    return records;
}

// Restores every edge to its original blocked state.
static void restoreCityPair(BlockedEdgeRecord* records)
{
    while (records != NULL)
    {
        BlockedEdgeRecord* currentRecord = records;

        currentRecord->edge->blocked = currentRecord->wasBlocked;
        records = records->next;

        delete currentRecord;
    }
}

// Returns the best route to a destination.
RouteResult dijkstra(
    Graph& graph,
    int startCity,
    int destCity,
    int optimizeBy,
    int transportMode)
{
    return runDijkstra(
        graph,
        startCity,
        destCity,
        optimizeBy,
        transportMode,
        NULL);
}

// Calculates the best value for every city.
void dijkstraAll(
    Graph& graph,
    int startCity,
    int optimizeBy,
    int transportMode,
    int bestValueOut[])
{
    if (bestValueOut == NULL)
    {
        return;
    }

    runDijkstra(
        graph,
        startCity,
        -1,
        optimizeBy,
        transportMode,
        bestValueOut);
}

// Finds the best route and up to two alternative routes.
void topRoutes(
    Graph& graph,
    int startCity,
    int destCity,
    int optimizeBy,
    int transportMode,
    RouteResult bestRoutesOut[3])
{
    // Initialise all three output slots.
    for (int i = 0; i < 3; i++)
    {
        initRouteResult(bestRoutesOut[i]);
    }

    // Calculate the normal best route.
    bestRoutesOut[0] = dijkstra(
        graph,
        startCity,
        destCity,
        optimizeBy,
        transportMode);

    if (!bestRoutesOut[0].found)
    {
        return;
    }

    RouteResult candidates[MAX_CITIES - 1];
    bool selected[MAX_CITIES - 1];

    int candidateCount = 0;

    for (int i = 0; i < MAX_CITIES - 1; i++)
    {
        initRouteResult(candidates[i]);
        selected[i] = false;
    }

    int bestRouteValue = getRouteValue(bestRoutesOut[0], optimizeBy);

    // Temporarily block each jump of the best route.
    for (int i = 0; i < bestRoutesOut[0].pathLen - 1; i++)
    {
        int firstCity = bestRoutesOut[0].path[i];
        int secondCity = bestRoutesOut[0].path[i + 1];

        BlockedEdgeRecord* records = blockCityPair(
            graph,
            firstCity,
            secondCity);

        RouteResult alternativeRoute = dijkstra(
            graph,
            startCity,
            destCity,
            optimizeBy,
            transportMode);

        // Always restore the original edge states.
        restoreCityPair(records);

        if (!alternativeRoute.found)
        {
            continue;
        }

        // Alternatives must not be better than the best route.
        int alternativeValue = getRouteValue(alternativeRoute, optimizeBy);

        if (alternativeValue < bestRouteValue)
        {
            continue;
        }

        // Discard the original best city sequence.
        if (sameCitySequence(alternativeRoute, bestRoutesOut[0]))
        {
            continue;
        }

        // Discard duplicate alternative routes.
        bool duplicate = false;

        for (int j = 0; j < candidateCount; j++)
        {
            if (sameCitySequence(alternativeRoute, candidates[j]))
            {
                duplicate = true;
                break;
            }
        }

        if (duplicate)
        {
            continue;
        }

        if (candidateCount < MAX_CITIES - 1)
        {
            candidates[candidateCount] = alternativeRoute;
            candidateCount++;
        }
    }

    // Select the two alternatives with the smallest values.
    for (int slot = 1; slot < 3; slot++)
    {
        int bestCandidateIndex = -1;
        int smallestValue = INFINITY_VALUE;

        for (int i = 0; i < candidateCount; i++)
        {
            if (selected[i])
            {
                continue;
            }

            int candidateValue = getRouteValue(candidates[i], optimizeBy);

            if (bestCandidateIndex == -1 ||
                candidateValue < smallestValue)
            {
                smallestValue = candidateValue;
                bestCandidateIndex = i;
            }
        }

        if (bestCandidateIndex == -1)
        {
            break;
        }

        bestRoutesOut[slot] = candidates[bestCandidateIndex];
        selected[bestCandidateIndex] = true;
    }
}
