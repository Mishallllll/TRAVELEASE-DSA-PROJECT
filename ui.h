// ui.h
// Everything the user sees or types: menus, input checking and printing.
// Owner: Member 3.

#ifndef UI_H
#define UI_H

#include "common.h"

// ----- Input -----
int  readInt(const char* questionText, int minValue, int maxValue);   // repeats until a valid number is typed
int  selectCity(const Graph& graph, const char* questionText);        // returns a city index (0-based)
int  selectOptimizeBy();                                              // GOAL_DIST, GOAL_TIME or GOAL_COST
int  selectTransportMode();                                           // MODE_ANY, MODE_ROAD, MODE_RAIL or MODE_AIR
void waitForEnter();

// ----- Text helpers -----
const char* modeName(int transportMode);
const char* optimizeByName(int optimizeBy);
void formatTime(int minutes, char* outputText);                       // e.g. "19 h 30 min"
void formatCost(int cost, char* outputText);                          // e.g. "Rs 6,500"
void formatMeasurement(int optimizeBy, int value, char* outputText);  // km, time or cost depending on optimizeBy
void routeToText(const Graph& graph, const RouteResult& result, char* outputText, int outputSize);

// ----- Output -----
void showMainMenu();
void printRouteCard(const Graph& graph, const RouteResult& result);
void printComparisonTable(const Graph& graph, const RouteResult results[], int rowCount);

#endif
