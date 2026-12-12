// route_extra.h
// Route through a required city.
// Owner: Member 1.

#ifndef ROUTE_EXTRA_H
#define ROUTE_EXTRA_H

#include "common.h"

RouteResult routeVia(Graph& graph, int startCity, int viaCity, int destCity, int optimizeBy, int transportMode);

#endif
