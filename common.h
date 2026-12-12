// common.h
// Shared constants and structs used by every module.
// Owner: Member 1. Frozen after Day 1 - change only with the whole team's agreement.

#ifndef COMMON_H
#define COMMON_H

#define MAX_CITIES 10
#define MAX_NAME 30
#define INFINITY_VALUE 1000000000
#define TRANSFER_PENALTY 60     // minutes added when the route changes mode

// Transport modes
#define MODE_ANY  -1            // no filter (also used for "no jump" at the start city)
#define MODE_ROAD  0
#define MODE_RAIL  1
#define MODE_AIR   2

// Optimisation goals
#define GOAL_DIST 0
#define GOAL_TIME 1
#define GOAL_COST 2

// One connection leaving a city (node of the adjacency list)
struct Edge {
    int dest;
    int mode;                   // MODE_ROAD, MODE_RAIL or MODE_AIR
    int dist, time, cost;       // km, minutes, rupees
    bool blocked;               // used by topRoutes to ignore an edge temporarily
    Edge* next;
};

struct City {
    char name[MAX_NAME];
    bool hasAirport;
    Edge* head;                 // head of this city's adjacency list
};

struct Graph {
    City cities[MAX_CITIES];
    int count;
};

// Answer returned by every routing algorithm
struct RouteResult {
    bool found;
    int path[MAX_CITIES];       // city indexes from start to destination
    int pathLen;
    int jumpMode[MAX_CITIES];    // jumpMode[i] = mode used to arrive at path[i] (jumpMode[0] = MODE_ANY)
    int totalDist, totalTime, totalCost;
    int nodesExplored;
};

#endif
