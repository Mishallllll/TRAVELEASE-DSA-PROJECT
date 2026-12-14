#include "graph.h"
#include <iostream>
#include <cstring>

using namespace std;

void initGraph(Graph &graph) {
    graph.count = 0;
    for (int i = 0; i < MAX_CITIES; i++) {
        graph.cities[i].name[0] = '\0';
        graph.cities[i].hasAirport = false;
        graph.cities[i].head = nullptr;
    }
}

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

void addEdge(Graph &graph, int fromCity, int toCity, int transportMode, int distance, int time, int cost) {
    if (fromCity < 0 || fromCity >= graph.count || toCity < 0 || toCity >= graph.count) {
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
}

bool loadCities(Graph &graph, const char *fileName) {
    (void)graph;
    (void)fileName;
    return false;
}

bool loadLinks(Graph &graph, const char *fileName) {
    (void)graph;
    (void)fileName;
    return false;
}

bool removeEdge(Graph &graph, int fromCity, int toCity, int transportMode) {
    (void)graph;
    (void)fromCity;
    (void)toCity;
    (void)transportMode;
    return false;
}

void printGraph(const Graph &graph) {
    (void)graph;
}

void freeGraph(Graph &graph) {
    (void)graph;
}