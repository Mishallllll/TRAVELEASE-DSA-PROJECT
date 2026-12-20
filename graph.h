


#ifndef GRAPH_H
#define GRAPH_H

#include "common.h"

void initGraph(Graph& graph);
bool loadCities(Graph& graph, const char* fileName);
bool loadLinks(Graph& graph, const char* fileName);
void addEdge(Graph& graph, int fromCity, int toCity, int transportMode, int distance, int time, int cost);
bool removeEdge(Graph& graph, int fromCity, int toCity, int transportMode);
int  findCity(const Graph& graph, const char* cityName);     
void printGraph(const Graph& graph);
void freeGraph(Graph& graph);

#endif
