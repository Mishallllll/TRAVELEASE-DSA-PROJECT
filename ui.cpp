// ui.cpp
// Colours, banner, menus, safe input reading and all printing.
// Owner: Member 3.

#include <iostream>
#include <iomanip>
#include <cstring>
#include <cstdlib>
#include "ui.h"
#include "search.h"

using std::cin;
using std::cout;
using std::left;
using std::right;
using std::setw;

// ---------------------------------------------------------------
// Small drawing helpers (private to this file)
// ---------------------------------------------------------------

// Number of characters on screen. Box and arrow symbols use several bytes in UTF-8,
// so strlen() would give the wrong width; here every byte that is not a
// "continuation byte" (10xxxxxx) counts as one character.
static int displayLength(const char* text) {
    int length = 0;
    for (int i = 0; text[i] != '\0'; i++) {
        unsigned char byte = (unsigned char)text[i];
        if ((byte & 0xC0) != 0x80) length++;
    }
    return length;
}

static void printSpaces(int count) {
    for (int i = 0; i < count; i++) cout << ' ';
}

// Prints a symbol (for example "═") several times.
static void printRepeated(const char* symbol, int count) {
    for (int i = 0; i < count; i++) cout << symbol;
}

// Prints text and pads it with spaces up to 'width' screen characters.
static void printPadded(const char* text, int width) {
    cout << text;
    printSpaces(width - displayLength(text));
}

// Top, middle or bottom border of a box, e.g. "╔════╗".
static void printBorder(int margin, const char* leftCorner, const char* fill, const char* rightCorner, int innerWidth) {
    printSpaces(margin);
    cout << CYAN << leftCorner;
    printRepeated(fill, innerWidth);
    cout << rightCorner << RESET << '\n';
}

// One line inside a box: "║" + indent + coloured text + padding + "║".
static void printBoxLine(int margin, const char* textColor, const char* text, int innerWidth, int leftIndent) {
    printSpaces(margin);
    cout << CYAN << "║";
    printSpaces(leftIndent);
    cout << textColor << text << RESET << CYAN;
    printSpaces(innerWidth - leftIndent - displayLength(text));
    cout << "║" << RESET << '\n';
}

static void printCenteredBoxLine(int margin, const char* textColor, const char* text, int innerWidth) {
    printBoxLine(margin, textColor, text, innerWidth, (innerWidth - displayLength(text)) / 2);
}

// One numbered line of the main menu: "║  1.  Find the best route      ║"
static void printMenuItem(const char* number, const char* label, const char* numberColor, int innerWidth) {
    cout << CYAN << "  ║  " << numberColor << number << RESET << "  " << label;
    int used = 2 + displayLength(number) + 2 + displayLength(label);
    printSpaces(innerWidth - used);
    cout << CYAN << "║" << RESET << '\n';
}

// ---------------------------------------------------------------
// Screen layout
// ---------------------------------------------------------------
void clearScreen() {
    cout << "\033[2J\033[H";
}

void printBanner() {
    const int bannerWidth = 76;      // characters between the two vertical borders
    const int travelIndent = 13;     // centres the 50-character-wide word TRAVEL
    const int easeIndent = 22;       // centres the 32-character-wide word EASE

    // >>> Change the three names on the next line (keep the whole line under 70 characters). <<<
    const char* groupNames = "Group: Member 1  •  Member 2  •  Member 3";

    // The word TRAVELEASE is too wide for one line, so it is drawn as two stacked words.
    const char* travelRows[6] = {
        "████████╗██████╗  █████╗ ██╗   ██╗███████╗██╗     ",
        "╚══██╔══╝██╔══██╗██╔══██╗██║   ██║██╔════╝██║     ",
        "   ██║   ██████╔╝███████║██║   ██║█████╗  ██║     ",
        "   ██║   ██╔══██╗██╔══██║╚██╗ ██╔╝██╔══╝  ██║     ",
        "   ██║   ██║  ██║██║  ██║ ╚████╔╝ ███████╗███████╗",
        "   ╚═╝   ╚═╝  ╚═╝╚═╝  ╚═╝  ╚═══╝  ╚══════╝╚══════╝"
    };
    const char* easeRows[6] = {
        "███████╗ █████╗ ███████╗███████╗",
        "██╔════╝██╔══██╗██╔════╝██╔════╝",
        "█████╗  ███████║███████╗█████╗  ",
        "██╔══╝  ██╔══██║╚════██║██╔══╝  ",
        "███████╗██║  ██║███████║███████╗",
        "╚══════╝╚═╝  ╚═╝╚══════╝╚══════╝"
    };

    printBorder(0, "╔", "═", "╗", bannerWidth);
    printCenteredBoxLine(0, "", "", bannerWidth);
    for (int i = 0; i < 6; i++) {
        printBoxLine(0, YELLOW, travelRows[i], bannerWidth, travelIndent);
    }
    for (int i = 0; i < 6; i++) {
        printBoxLine(0, ORANGE, easeRows[i], bannerWidth, easeIndent);
    }
    printCenteredBoxLine(0, "", "", bannerWidth);
    printCenteredBoxLine(0, BRIGHT_YELLOW, groupNames, bannerWidth);
    printCenteredBoxLine(0, "", "", bannerWidth);
    printCenteredBoxLine(0, GREEN,   "✈ SMART TRAVEL PLANNER ✈", bannerWidth);
    printCenteredBoxLine(0, MAGENTA, "Discover Routes • Compare Fares • Save Time", bannerWidth);
    printCenteredBoxLine(0, BLUE,    "Railways  |  Flights  |  Highways", bannerWidth);
    printCenteredBoxLine(0, WHITE,   "Dijkstra • BFS • DFS • Heap • Stack • Queue", bannerWidth);
    printCenteredBoxLine(0, "", "", bannerWidth);
    printBorder(0, "╚", "═", "╝", bannerWidth);
}

void printMainMenu() {
    const int menuWidth = 54;

    cout << '\n';
    printBorder(2, "╔", "═", "╗", menuWidth);
    printCenteredBoxLine(2, YELLOW BOLD, "✦ MAIN MENU ✦", menuWidth);
    printBorder(2, "╠", "═", "╣", menuWidth);
    printMenuItem("1.", "Find the Best Route",                GREEN, menuWidth);
    printMenuItem("2.", "Compare All Options for a Trip",     GREEN, menuWidth);
    printMenuItem("3.", "Top 3 Routes",                       GREEN, menuWidth);
    printMenuItem("4.", "Route Through a Required City",      GREEN, menuWidth);
    printMenuItem("5.", "Cities Reachable Within a Limit",    GREEN, menuWidth);
    printMenuItem("6.", "View the Transport Network",         GREEN, menuWidth);
    printMenuItem("0.", "Exit Planner",                       RED,   menuWidth);
    printBorder(2, "╚", "═", "╝", menuWidth);
}

// The title sits between two lines and is centred:
//   ══════════════════════════════════════════════════
//                  FIND THE BEST ROUTE
//   ══════════════════════════════════════════════════
void printSectionHeader(const char* title) {
    const int totalWidth = 50;
    int leftSpaces = (totalWidth - displayLength(title)) / 2;
    if (leftSpaces < 0) leftSpaces = 0;

    cout << CYAN << "\n  ";
    printRepeated("═", totalWidth);
    cout << "\n  ";
    printSpaces(leftSpaces);
    cout << title << "\n  ";
    printRepeated("═", totalWidth);
    cout << RESET << '\n';
}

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

// Keeps asking until the user types a whole number between minValue and maxValue.
// If the input ends (Ctrl+D / end of file) it returns minValue so the program can finish.
int readInt(const char* questionText, int minValue, int maxValue) {
    char line[100];
    while (true) {
        cout << YELLOW << "\n  ➤ " << questionText << RESET;
        if (!readLine(line, sizeof(line))) return minValue;

        char* end = NULL;
        long number = strtol(line, &end, 10);     // converts the digits at the start of the line
        bool hasDigits = (end != line);
        while (*end == ' ' || *end == '\t') end++;   // spaces after the number are fine

        if (hasDigits && *end == '\0' && number >= minValue && number <= maxValue) {
            return (int)number;
        }
        cout << RED << "  Please enter a number between " << minValue << " and " << maxValue << "." << RESET << '\n';
    }
}

int selectCity(const Graph& graph, const char* questionText) {
    cout << '\n';
    for (int i = 0; i < graph.count; i++) {
        cout << "  " << YELLOW << setw(2) << (i + 1) << "." << RESET << ' ' << graph.cities[i].name;
        if (graph.cities[i].hasAirport) cout << GREEN << "  ✈" << RESET;
        cout << '\n';
    }
    return readInt(questionText, 1, graph.count) - 1;
}

int selectOptimizeBy() {
    cout << CYAN << "\n  What matters most?\n" << RESET;
    cout << "  " << YELLOW << "1." << RESET << " Shortest distance\n";
    cout << "  " << YELLOW << "2." << RESET << " Least time\n";
    cout << "  " << YELLOW << "3." << RESET << " Lowest cost\n";
    int choice = readInt("Choose 1-3: ", 1, 3);
    const int goals[3] = {GOAL_DIST, GOAL_TIME, GOAL_COST};
    return goals[choice - 1];
}

int selectTransportMode() {
    cout << CYAN << "\n  Transport mode?\n" << RESET;
    cout << "  " << YELLOW << "1." << RESET << " Any (mix allowed)\n";
    cout << "  " << YELLOW << "2." << RESET << " Road only\n";
    cout << "  " << YELLOW << "3." << RESET << " Rail only\n";
    cout << "  " << YELLOW << "4." << RESET << " Air only\n";
    int choice = readInt("Choose 1-4: ", 1, 4);
    const int modes[4] = {MODE_ANY, MODE_ROAD, MODE_RAIL, MODE_AIR};
    return modes[choice - 1];
}

void waitForEnter() {
    char line[100];
    cout << YELLOW << "\n  Press ENTER to continue..." << RESET;
    readLine(line, sizeof(line));
}

// ---------------------------------------------------------------
// Text helpers
// ---------------------------------------------------------------
// The mode constants start at MODE_ANY (-1), so "transportMode + 1" is the position in each list below.
const char* modeName(int transportMode) {
    const char* names[4] = {"any", "road", "rail", "air"};
    return names[transportMode + 1];
}

// The goal constants are 0, 1, 2, so they can be used directly as the position.
const char* optimizeByName(int optimizeBy) {
    const char* names[3] = {"distance", "time", "cost"};
    return names[optimizeBy];
}

// Mode text with a symbol, used in the last column of the route table.
static const char* modeLabel(int transportMode) {
    const char* labels[4] = {"-", "🚗 Road", "🚆 Rail", "✈  Air"};
    return labels[transportMode + 1];
}

// One colour per transport mode, used in the route table and the comparison table.
static const char* modeColor(int transportMode) {
    const char* colors[4] = {WHITE, YELLOW, BRIGHT_BLUE, BRIGHT_CYAN};
    return colors[transportMode + 1];
}

// True when every jump of the route uses the same transport mode.
static bool allJumpsSameMode(const RouteResult& result) {
    for (int i = 2; i < result.pathLen; i++) {
        if (result.jumpMode[i] != result.jumpMode[1]) return false;
    }
    return true;
}

// Colour for a whole route: the colour of its mode, or magenta if it mixes modes.
static const char* routeTextColor(const RouteResult& result) {
    if (!result.found || result.pathLen < 2) return "";
    if (!allJumpsSameMode(result)) return MAGENTA;
    return modeColor(result.jumpMode[1]);
}

// Small key that explains the colours.
static void printModeLegend() {
    cout << "  " << GRAY << "Colours: " << RESET
         << YELLOW << "Road" << RESET << "  "
         << BRIGHT_BLUE << "Rail" << RESET << "  "
         << BRIGHT_CYAN << "Air" << RESET << "  "
         << MAGENTA << "Mixed" << RESET << '\n';
}

// Adds a whole number to the end of text. It prints the front digits first (recursion),
// then the last digit: 6500 -> "650" then "0".
static void appendNumber(char* text, int number) {
    if (number >= 10) appendNumber(text, number / 10);
    int length = (int)strlen(text);
    text[length] = (char)('0' + number % 10);
    text[length + 1] = '\0';
}

// Same, but with a comma before every group of 3 digits: 6500 -> "6,500".
static void appendWithCommas(char* text, int number) {
    if (number >= 1000) {
        appendWithCommas(text, number / 1000);
        strcat(text, ",");
        int lastThree = number % 1000;
        if (lastThree < 100) strcat(text, "0");   // 5 must print as "005"
        if (lastThree < 10)  strcat(text, "0");
        appendNumber(text, lastThree);
    } else {
        appendNumber(text, number);
    }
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
    strcpy(outputText, "Rs ");
    appendWithCommas(outputText, cost);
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
        appendText(outputText, outputSize, " (");
        appendText(outputText, outputSize, allJumpsSameMode(result) ? modeName(result.jumpMode[1]) : "mixed");
        appendText(outputText, outputSize, ")");
    }
}

// ---------------------------------------------------------------
// Route card (step-by-step table)
// ---------------------------------------------------------------

// Finds the edge that was used to jump from one city to the next, so its own
// distance, time and cost can be shown. Returns NULL if there is none.
static const Edge* findJumpEdge(const Graph& graph, int fromCity, int toCity, int transportMode) {
    for (const Edge* edge = graph.cities[fromCity].head; edge != NULL; edge = edge->next) {
        if (edge->dest == toCity && edge->mode == transportMode) return edge;
    }
    return NULL;
}

void printRouteCard(const Graph& graph, const RouteResult& result) {
    const int lineWidth = 72;
    const int segmentWidth = 30;

    cout << '\n';
    if (!result.found) {
        cout << ORANGE << "  ✗ No route available\n" << RESET;
        return;
    }

    char routeText[300];
    routeToText(graph, result, routeText, sizeof(routeText));
    cout << GREEN << "  ─── Route found ───────────────────────────────\n" << RESET;
    cout << "  " << YELLOW << "Route: " << RESET << routeTextColor(result) << routeText << RESET << '\n';

    cout << "\n  Step-by-step breakdown:\n  " << CYAN;
    printRepeated("─", lineWidth);
    cout << RESET << "\n  " << YELLOW;
    printPadded("Segment", segmentWidth);
    cout << left << setw(10) << "Dist(km)" << setw(11) << "Time(min)" << setw(10) << "Cost(Rs)" << "Mode"
         << right << RESET << "\n  " << CYAN;
    printRepeated("─", lineWidth);
    cout << RESET << '\n';

    int transferCount = 0;
    for (int i = 1; i < result.pathLen; i++) {
        int fromCity = result.path[i - 1];
        int toCity = result.path[i];

        char segmentText[100];
        segmentText[0] = '\0';
        appendText(segmentText, sizeof(segmentText), graph.cities[fromCity].name);
        appendText(segmentText, sizeof(segmentText), " → ");
        appendText(segmentText, sizeof(segmentText), graph.cities[toCity].name);

        const Edge* edge = findJumpEdge(graph, fromCity, toCity, result.jumpMode[i]);
        cout << "  ";
        printPadded(segmentText, segmentWidth);
        if (edge != NULL) {
            cout << left << setw(10) << edge->dist << setw(11) << edge->time << setw(10) << edge->cost << right;
        } else {
            cout << left << setw(10) << "-" << setw(11) << "-" << setw(10) << "-" << right;
        }
        cout << modeColor(result.jumpMode[i]) << modeLabel(result.jumpMode[i]) << RESET << '\n';

        if (i >= 2 && result.jumpMode[i] != result.jumpMode[i - 1]) transferCount++;
    }

    cout << "  " << CYAN;
    printRepeated("─", lineWidth);
    cout << RESET << "\n  " << GREEN;
    printPadded("TOTAL", segmentWidth);
    cout << left << setw(10) << result.totalDist << setw(11) << result.totalTime << setw(10) << result.totalCost
         << right << RESET << "\n  " << CYAN;
    printRepeated("─", lineWidth);
    cout << RESET << '\n';

    char timeText[40];
    char costText[40];
    formatTime(result.totalTime, timeText);
    formatCost(result.totalCost, costText);
    cout << "  " << YELLOW << "Total: " << RESET << result.totalDist << " km  |  " << timeText << "  |  " << costText << '\n';
    cout << "  " << YELLOW << "Stops: " << RESET << (result.pathLen > 2 ? result.pathLen - 2 : 0)
         << "   " << YELLOW << "Transfers: " << RESET << transferCount
         << "   " << YELLOW << "Cities explored: " << RESET << result.nodesExplored << '\n';
    if (transferCount > 0) {
        cout << "  " << GRAY << "(The total time includes " << TRANSFER_PENALTY << " min for each transfer.)" << RESET << '\n';
    }
    printModeLegend();
}

// ---------------------------------------------------------------
// Comparison table
// ---------------------------------------------------------------
static const int METHOD_WIDTH = 20;
static const int TIME_WIDTH = 12;
static const int COST_WIDTH = 10;
static const int TABLE_LINE_WIDTH = 72;

// Prints one table row: method, time and cost in fixed columns. The route can be long,
// so it goes on its own indented line underneath and never pushes the columns out of line.
static void printTableRow(const char* methodColor, const char* method,
                          const char* routeColor, const char* route,
                          const char* time, const char* cost) {
    cout << "  " << methodColor;
    printPadded(method, METHOD_WIDTH);
    cout << RESET << ' ';
    printPadded(time, TIME_WIDTH);
    cout << ' ';
    printPadded(cost, COST_WIDTH);
    cout << '\n';
    if (route[0] != '\0') {
        cout << "      " << routeColor << route << RESET << '\n';
    }
}

static void printTableLine() {
    cout << "  " << CYAN;
    printRepeated("─", TABLE_LINE_WIDTH);
    cout << RESET << '\n';
}

void printComparisonTable(const Graph& graph, const RouteResult results[], int rowCount) {
    cout << '\n';
    printTableLine();
    printTableRow(YELLOW, "Method", "", "", "Time", "Cost");
    printTableLine();

    for (int row = 0; row < rowCount; row++) {
        if (!results[row].found) {
            printTableRow(GREEN, getComparisonLabel(row), ORANGE, "No route available", "-", "-");
            continue;
        }
        char routeText[300];
        char timeText[40];
        char costText[40];
        routeToText(graph, results[row], routeText, sizeof(routeText));
        formatTime(results[row].totalTime, timeText);
        formatCost(results[row].totalCost, costText);
        printTableRow(GREEN, getComparisonLabel(row), routeTextColor(results[row]), routeText, timeText, costText);
    }
    printTableLine();
    printModeLegend();
}
