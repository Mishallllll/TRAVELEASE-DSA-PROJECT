// ui.cpp
// Menus, safe input reading and all printing.
// Owner: Member 3.

#include <iostream>
#include <iomanip>
#include <cstring>
#include "ui.h"
#include "search.h"

using std::cin;
using std::cout;
using std::left;
using std::right;
using std::setw;

// ---------------------------------------------------------------
// Input
// ---------------------------------------------------------------

// Reads one line into buffer (without the newline). Returns false on end of input.
static bool readLine(char* buffer, int bufferSize) {
    buffer[0] = '\0';
    cin.getline(buffer, bufferSize);

    if (cin.eof() && buffer[0] == '\0') return false;   // nothing left to read

    if (cin.fail() && !cin.eof()) {
        // the line was longer than the buffer: clear the error and throw away the rest of it
        cin.clear();
        cin.ignore(10000, '\n');
    }
    return true;
}

// Turns text such as "  42 " into the number 42. Returns false for anything else
// (empty text, letters, a minus sign, or a number that is far too large).
static bool parseWholeNumber(const char* text, int& number) {
    int i = 0;
    while (text[i] == ' ' || text[i] == '\t') i++;

    int digitCount = 0;
    long value = 0;
    while (text[i] >= '0' && text[i] <= '9') {
        value = value * 10 + (text[i] - '0');
        digitCount++;
        if (digitCount > 9) return false;   // too many digits for an int
        i++;
    }
    if (digitCount == 0) return false;

    while (text[i] == ' ' || text[i] == '\t') i++;
    if (text[i] != '\0') return false;      // something other than spaces after the number

    number = (int)value;
    return true;
}

// Keeps asking until the user types a whole number between minValue and maxValue.
// If the input ends (Ctrl+D / end of file) it returns minValue so the program can finish.
int readInt(const char* questionText, int minValue, int maxValue) {
    char line[100];
    while (true) {
        cout << questionText;
        if (!readLine(line, sizeof(line))) return minValue;

        int number = 0;
        if (parseWholeNumber(line, number) && number >= minValue && number <= maxValue) {
            return number;
        }
        cout << "  Please enter a number between " << minValue << " and " << maxValue << ".\n";
    }
}

int selectCity(const Graph& graph, const char* questionText) {
    cout << "\nCities:\n";
    for (int i = 0; i < graph.count; i++) {
        cout << "  " << setw(2) << (i + 1) << ". " << graph.cities[i].name;
        if (graph.cities[i].hasAirport) cout << "  (airport)";
        cout << '\n';
    }
    return readInt(questionText, 1, graph.count) - 1;
}

int selectOptimizeBy() {
    cout << "\nWhat matters most?\n";
    cout << "  1. Shortest distance\n";
    cout << "  2. Least time\n";
    cout << "  3. Lowest cost\n";
    int choice = readInt("Choose 1-3: ", 1, 3);
    if (choice == 1) return GOAL_DIST;
    if (choice == 2) return GOAL_TIME;
    return GOAL_COST;
}

int selectTransportMode() {
    cout << "\nTransport mode?\n";
    cout << "  1. Any (mix allowed)\n";
    cout << "  2. Road only\n";
    cout << "  3. Rail only\n";
    cout << "  4. Air only\n";
    int choice = readInt("Choose 1-4: ", 1, 4);
    if (choice == 2) return MODE_ROAD;
    if (choice == 3) return MODE_RAIL;
    if (choice == 4) return MODE_AIR;
    return MODE_ANY;
}

void waitForEnter() {
    char line[100];
    cout << "\nPress Enter to continue...";
    readLine(line, sizeof(line));
}

// ---------------------------------------------------------------
// Text helpers
// ---------------------------------------------------------------
const char* modeName(int transportMode) {
    if (transportMode == MODE_ROAD) return "road";
    if (transportMode == MODE_RAIL) return "rail";
    if (transportMode == MODE_AIR)  return "air";
    return "any";
}

const char* optimizeByName(int optimizeBy) {
    if (optimizeBy == GOAL_DIST) return "distance";
    if (optimizeBy == GOAL_TIME) return "time";
    return "cost";
}

// Writes a non-negative whole number as text into digitsOut (needs at least 12 characters).
// 6500 -> "6500", 0 -> "0"
static void numberToText(int number, char* digitsOut) {
    char reversed[12];
    int count = 0;

    if (number == 0) {
        reversed[count++] = '0';
    }
    while (number > 0) {
        reversed[count++] = (char)('0' + number % 10);
        number = number / 10;
    }
    for (int i = 0; i < count; i++) {
        digitsOut[i] = reversed[count - 1 - i];
    }
    digitsOut[count] = '\0';
}

// Adds a whole number to the end of text.
static void appendNumber(char* text, int number) {
    char digits[12];
    numberToText(number, digits);
    strcat(text, digits);
}

// 125 -> "2 h 5 min", 120 -> "2 h", 45 -> "45 min"
void formatTime(int minutes, char* outputText) {
    int hours = minutes / 60;
    int leftoverMinutes = minutes % 60;

    outputText[0] = '\0';
    if (hours > 0) {
        appendNumber(outputText, hours);
        strcat(outputText, " h");
    }
    if (hours > 0 && leftoverMinutes > 0) {
        strcat(outputText, " ");
    }
    if (leftoverMinutes > 0 || hours == 0) {
        appendNumber(outputText, leftoverMinutes);
        strcat(outputText, " min");
    }
}

// 6500 -> "Rs 6,500"
void formatCost(int cost, char* outputText) {
    char digits[12];
    numberToText(cost, digits);
    int digitCount = (int)strlen(digits);

    int position = 0;
    outputText[position++] = 'R';
    outputText[position++] = 's';
    outputText[position++] = ' ';
    for (int i = 0; i < digitCount; i++) {
        outputText[position++] = digits[i];
        int digitsStillToCome = digitCount - 1 - i;
        if (digitsStillToCome > 0 && digitsStillToCome % 3 == 0) outputText[position++] = ',';
    }
    outputText[position] = '\0';
}

// Formats a value as km, time or cost, depending on what we are optimising by.
void formatMeasurement(int optimizeBy, int value, char* outputText) {
    if (optimizeBy == GOAL_DIST) {
        outputText[0] = '\0';
        appendNumber(outputText, value);
        strcat(outputText, " km");
    } else if (optimizeBy == GOAL_TIME) {
        formatTime(value, outputText);
    } else {
        formatCost(value, outputText);
    }
}

// Adds text to the end of buffer without overflowing it.
static void appendText(char* buffer, int bufferSize, const char* textToAdd) {
    int roomLeft = bufferSize - (int)strlen(buffer) - 1;
    if (roomLeft > 0) strncat(buffer, textToAdd, roomLeft);
}

// "Lahore > Multan > Karachi (rail)"; a route that mixes modes ends with "(mixed)"
void routeToText(const Graph& graph, const RouteResult& result, char* outputText, int outputSize) {
    outputText[0] = '\0';
    if (!result.found) return;

    for (int i = 0; i < result.pathLen; i++) {
        if (i > 0) appendText(outputText, outputSize, " > ");
        appendText(outputText, outputSize, graph.cities[result.path[i]].name);
    }

    if (result.pathLen >= 2) {
        bool allJumpsSameMode = true;
        for (int i = 2; i < result.pathLen; i++) {
            if (result.jumpMode[i] != result.jumpMode[1]) allJumpsSameMode = false;
        }
        appendText(outputText, outputSize, " (");
        appendText(outputText, outputSize, allJumpsSameMode ? modeName(result.jumpMode[1]) : "mixed");
        appendText(outputText, outputSize, ")");
    }
}

// ---------------------------------------------------------------
// Output
// ---------------------------------------------------------------
void showMainMenu() {
    cout << "\n==============================================\n";
    cout << "            TRAVEL ROUTE PLANNER\n";
    cout << "==============================================\n";
    cout << "  1. Find the best route\n";
    cout << "  2. Compare all options for a trip\n";
    cout << "  3. Top 3 routes\n";
    cout << "  4. Route through a required city\n";
    cout << "  5. Cities reachable within a limit\n";
    cout << "  6. Show the transport network\n";
    cout << "  7. Run the built-in tests\n";
    cout << "  0. Exit\n";
    cout << "==============================================\n";
}

void printRouteCard(const Graph& graph, const RouteResult& result) {
    cout << "\n----------------------------------------------\n";
    if (!result.found) {
        cout << " No route available\n";
        cout << "----------------------------------------------\n";
        return;
    }

    char routeText[300];
    char valueText[40];
    routeToText(graph, result, routeText, sizeof(routeText));
    cout << " Route     : " << routeText << '\n';

    int transferCount = 0;
    for (int i = 1; i < result.pathLen; i++) {
        cout << " Jump " << i << "    : " << graph.cities[result.path[i - 1]].name
             << " --(" << modeName(result.jumpMode[i]) << ")--> " << graph.cities[result.path[i]].name << '\n';
        if (i >= 2 && result.jumpMode[i] != result.jumpMode[i - 1]) transferCount++;
    }

    cout << " Distance  : " << result.totalDist << " km\n";
    formatTime(result.totalTime, valueText);
    cout << " Time      : " << valueText << '\n';
    formatCost(result.totalCost, valueText);
    cout << " Cost      : " << valueText << '\n';
    cout << " Stops     : " << (result.pathLen > 2 ? result.pathLen - 2 : 0) << '\n';
    cout << " Transfers : " << transferCount << " (" << TRANSFER_PENALTY
         << " min penalty each, already in the time)\n";
    cout << " Explored  : " << result.nodesExplored << " cities\n";
    cout << "----------------------------------------------\n";
}

// Prints one table row. Each column is padded to a fixed width so the columns line up.
static void printTableRow(const char* method, const char* route, const char* time, const char* cost) {
    cout << left << setw(20) << method << ' '
         << setw(46) << route << ' '
         << setw(12) << time << ' '
         << setw(10) << cost << right << '\n';
}

void printComparisonTable(const Graph& graph, const RouteResult results[], int rowCount) {
    cout << '\n';
    printTableRow("Method", "Route", "Time", "Cost");
    printTableRow("--------------------", "----------------------------------------------",
                  "------------", "----------");

    for (int row = 0; row < rowCount; row++) {
        if (!results[row].found) {
            printTableRow(getComparisonLabel(row), "No route available", "-", "-");
            continue;
        }
        char routeText[300];
        char timeText[40];
        char costText[40];
        routeToText(graph, results[row], routeText, sizeof(routeText));
        formatTime(results[row].totalTime, timeText);
        formatCost(results[row].totalCost, costText);
        printTableRow(getComparisonLabel(row), routeText, timeText, costText);
    }
}
