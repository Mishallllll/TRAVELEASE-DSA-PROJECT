// ui.h
// Everything the user sees or types: colours, banner, menus, input checking and printing.
// Owner: Member 3.

#ifndef UI_H
#define UI_H

#include "common.h"

// ----- Colours (ANSI escape codes) -----
// Set USE_COLOR to 0 if your terminal shows strange characters instead of colours.
// (On old Windows consoles, colours and box symbols may need the console set to UTF-8.)
#define USE_COLOR 1

#if USE_COLOR
    #define RESET   "\033[0m"
    #define BOLD    "\033[1m"
    #define RED     "\033[31m"
    #define GREEN   "\033[32m"
    #define YELLOW  "\033[33m"
    #define BLUE    "\033[34m"
    #define MAGENTA "\033[35m"
    #define CYAN    "\033[36m"
    #define WHITE   "\033[37m"
    #define GRAY          "\033[90m"
    #define ORANGE        "\033[38;5;208m"
    #define BRIGHT_RED    "\033[91m"
    #define BRIGHT_GREEN  "\033[92m"
    #define BRIGHT_YELLOW "\033[93m"
    #define BRIGHT_BLUE   "\033[94m"
    #define BRIGHT_CYAN   "\033[96m"
#else
    #define RESET   ""
    #define BOLD    ""
    #define RED     ""
    #define GREEN   ""
    #define YELLOW  ""
    #define BLUE    ""
    #define MAGENTA ""
    #define CYAN    ""
    #define WHITE   ""
    #define GRAY          ""
    #define ORANGE        ""
    #define BRIGHT_RED    ""
    #define BRIGHT_GREEN  ""
    #define BRIGHT_YELLOW ""
    #define BRIGHT_BLUE   ""
    #define BRIGHT_CYAN   ""
#endif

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

// ----- Screen layout -----
void clearScreen();
void printBanner();
void printMainMenu();
void printSectionHeader(const char* title);                           // "═══ TITLE ═════════"

// ----- Output -----
void printRouteCard(const Graph& graph, const RouteResult& result);
void printComparisonTable(const Graph& graph, const RouteResult results[], int rowCount);

#endif
