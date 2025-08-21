//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>

#define MAX_POINTS 100
#define MAX_ROUTES 10
#define MAX_ROUTE_POINTS 20

typedef struct {
    double lat;
    double lon;
} Point;

typedef struct {
    int numPoints;
    Point points[MAX_ROUTE_POINTS];
} Route;

Route routes[MAX_ROUTES];
int numRoutes = 0;

void addPoint(double lat, double lon) {
    Point p = {lat, lon};
    routes[numRoutes].points[routes[numRoutes].numPoints++] = p;
}

void addRoute() {
    numRoutes++;
}

void printRoute(int routeNum) {
    printf("Route %d:\n", routeNum);
    for (int i = 0; i < routes[routeNum].numPoints; i++) {
        printf("%.2f, %.2f\n", routes[routeNum].points[i].lat, routes[routeNum].points[i].lon);
    }
}

int main() {
    addRoute();
    addPoint(37.7749, -122.4194);
    addPoint(37.7746, -122.4196);
    addPoint(37.7748, -122.4189);
    addPoint(37.7738, -122.4186);
    addRoute();
    addPoint(37.7743, -122.4191);
    addPoint(37.7741, -122.4185);
    addPoint(37.7744, -122.4183);
    addPoint(37.7749, -122.4182);
    printRoute(0);
    printRoute(1);
    return 0;
}