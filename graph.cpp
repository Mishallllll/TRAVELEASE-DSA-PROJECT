// graph.cpp
// Graph storage, file loading and printing (implements graph.h).


#include "graph.h"
#include <iostream>
#include <cstring>
#include <fstream>
#include <iomanip>

using namespace std;

#define LINE_SIZE 256
#define MAX_LINK_VALUE 1000000   // larger numbers are rejected to avoid int overflow

// Reads one line and removes trailing spaces and '\r'. Returns false at end of file.
static bool readLine(ifstream &inputFile, char *line, int lineSize, bool &tooLong) {
    tooLong = false;
    inputFile.getline(line, lineSize);
    if (inputFile.bad()) {
        return false;
    }
    if (inputFile.fail()) {
        if (inputFile.eof()) {
            return false;
        }
        tooLong = true;          // keep the first part, throw away the rest
        inputFile.clear();
        inputFile.ignore(1000000, '\n');
    }
    int length = static_cast<int>(strlen(line));
    while (length > 0 && (line[length - 1] == ' ' || line[length - 1] == '\t'
                          || line[length - 1] == '\r')) {
        length--;
        line[length] = '\0';
    }
    return true;
}

// Converts a string of digits to a number. Rejects missing, negative or huge values.
static bool parseNumber(const char *text, int &value) {
    if (text == nullptr || text[0] == '\0') {
        return false;
    }
    value = 0;
    for (int i = 0; text[i] != '\0'; i++) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
        value = value * 10 + (text[i] - '0');
        if (value > MAX_LINK_VALUE) {
            return false;
        }
    }
    return true;
}

// Returns true if cityIndex refers to a loaded city.
static bool validCity(const Graph &graph, int cityIndex) {
    return cityIndex >= 0 && cityIndex < graph.count && cityIndex < MAX_CITIES;
}

// Returns the printable name of a transport mode.
static const char *modeName(int transportMode) {
    if (transportMode == MODE_ROAD) {
        return "Road";
    }
    if (transportMode == MODE_RAIL) {
        return "Rail";
    }
    if (transportMode == MODE_AIR) {
        return "Air";
    }
    return "Unknown";
}

// Sets up an empty graph.
void initGraph(Graph &graph) {
    graph.count = 0;
    for (int i = 0; i < MAX_CITIES; i++) {
        graph.cities[i].name[0] = '\0';
        graph.cities[i].head = nullptr;
        graph.cities[i].hasAirport = false;
    }
}

// Returns the index of the city with exactly this name, or -1.
int findCity(const Graph &graph, const char *cityName) {
    if (cityName == nullptr) {
        return -1;
    }
    for (int i = 0; i < graph.count; i++) {
        if (strcmp(graph.cities[i].name, cityName) == 0) {
            return i;
        }
    }
    return -1;
}

// Inserts a new one-way edge at the head of fromCity's list.
void addEdge(Graph &graph, int fromCity, int toCity, int transportMode, int distance, int time, int cost) {
    if (!validCity(graph, fromCity) || !validCity(graph, toCity)) {
        cout << "Invalid city index in addEdge" << endl;
        return;
    }

    Edge *newEdge = new Edge;
    newEdge->dest = toCity;
    newEdge->mode = transportMode;
    newEdge->dist = distance;
    newEdge->time = time;
    newEdge->cost = cost;
    newEdge->blocked = false;
    newEdge->next = graph.cities[fromCity].head;
    graph.cities[fromCity].head = newEdge;

    if (transportMode == MODE_AIR) {
        graph.cities[fromCity].hasAirport = true;
    }
}

// Loads one city name per line. Returns false if no city could be read.
bool loadCities(Graph &graph, const char *fileName) {
    ifstream inputFile(fileName);
    if (!inputFile) {
        return false;
    }

    char line[LINE_SIZE];
    bool tooLong = false;
    graph.count = 0;

    while (graph.count < MAX_CITIES && readLine(inputFile, line, LINE_SIZE, tooLong)) {
        const char *cityName = line;
        while (*cityName == ' ' || *cityName == '\t') {
            cityName++;
        }
        if (*cityName == '\0') {
            continue;            // skip blank lines
        }
        char *target = graph.cities[graph.count].name;
        int length = 0;
        while (length < MAX_NAME - 1 && cityName[length] != '\0') {
            target[length] = cityName[length];
            length++;
        }
        target[length] = '\0';
        graph.count++;
    }
    return graph.count > 0;
}

// Loads links and adds each one in both directions. Bad lines are skipped.
bool loadLinks(Graph &graph, const char *fileName) {
    ifstream inputFile(fileName);
    if (!inputFile) {
        return false;
    }

    char line[LINE_SIZE];
    bool tooLong = false;
    int lineNumber = 0;

    while (readLine(inputFile, line, LINE_SIZE, tooLong)) {
        lineNumber++;
        if (tooLong) {
            cout << "Warning: line " << lineNumber << " is too long, skipped." << endl;
            continue;
        }

        const char *firstName = strtok(line, " \t");
        if (firstName == nullptr) {
            continue;            // skip blank lines
        }
        const char *secondName = strtok(nullptr, " \t");
        int values[4] = {0, 0, 0, 0};   // mode, distance, time, cost
        bool numbersValid = true;
        for (int i = 0; i < 4; i++) {
            if (!parseNumber(strtok(nullptr, " \t"), values[i])) {
                numbersValid = false;
            }
        }
        bool hasExtraText = strtok(nullptr, " \t") != nullptr;

        if (secondName == nullptr || !numbersValid || hasExtraText) {
            cout << "Warning: line " << lineNumber
                 << " has a wrong format or invalid number, skipped." << endl;
            continue;
        }

        int fromCity = findCity(graph, firstName);
        int toCity = findCity(graph, secondName);
        if (fromCity == -1 || toCity == -1) {
            cout << "Warning: line " << lineNumber << " has an unknown city, skipped." << endl;
            continue;
        }

        int transportMode = values[0];
        if (transportMode != MODE_ROAD && transportMode != MODE_RAIL
            && transportMode != MODE_AIR) {
            cout << "Warning: line " << lineNumber << " has an invalid mode, skipped." << endl;
            continue;
        }

        addEdge(graph, fromCity, toCity, transportMode, values[1], values[2], values[3]);
        addEdge(graph, toCity, fromCity, transportMode, values[1], values[2], values[3]);
    }
    return true;
}

// Removes the first edge matching destination and mode. Returns true if removed.
bool removeEdge(Graph &graph, int fromCity, int toCity, int transportMode) {
    if (!validCity(graph, fromCity)) {
        return false;
    }
    Edge *previous = nullptr;
    Edge *current = graph.cities[fromCity].head;

    while (current != nullptr) {
        if (current->dest == toCity && current->mode == transportMode) {
            if (previous == nullptr) {
                graph.cities[fromCity].head = current->next;
            } else {
                previous->next = current->next;
            }
            delete current;
            return true;
        }
        previous = current;
        current = current->next;
    }
    return false;
}

// Prints every city followed by its connections in aligned columns.
void printGraph(const Graph &graph) {
    for (int i = 0; i < graph.count; i++) {
        cout << endl << graph.cities[i].name;
        if (graph.cities[i].hasAirport) {
            cout << " (airport)";
        }
        cout << endl;
        cout << "    " << left << setw(MAX_NAME) << "Destination" << setw(8) << "Mode"
             << setw(12) << "Dist (km)" << setw(12) << "Time (min)" << "Cost (Rs)" << endl;

        for (const Edge *edge = graph.cities[i].head; edge != nullptr; edge = edge->next) {
            cout << "    " << left << setw(MAX_NAME) << graph.cities[edge->dest].name
                 << setw(8) << modeName(edge->mode) << setw(12) << edge->dist
                 << setw(12) << edge->time << edge->cost << endl;
        }
    }
    cout << right;               // restore default alignment for other modules
}

// Deletes every edge and empties the graph.
void freeGraph(Graph &graph) {
    for (int i = 0; i < MAX_CITIES; i++) {
        Edge *current = graph.cities[i].head;
        while (current != nullptr) {
            Edge *nextEdge = current->next;
            delete current;
            current = nextEdge;
        }
        graph.cities[i].head = nullptr;
    }
    graph.count = 0;
}
