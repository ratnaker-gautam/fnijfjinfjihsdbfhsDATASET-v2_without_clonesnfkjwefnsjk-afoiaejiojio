//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

#define PI 3.14159265358979323846

typedef struct {
    double lat;
    double lon;
} Point;

typedef struct {
    double x;
    double y;
    double z;
} Vector;

typedef struct {
    Point start;
    Point end;
    double distance;
} Route;

void rand_point(Point *p) {
    p->lat = rand() % 180 - 90;
    p->lon = rand() % 360 - 180;
}

void rand_route(Route *r) {
    rand_point(&r->start);
    rand_point(&r->end);
    r->distance = sqrt(pow(r->start.lat - r->end.lat, 2) + pow(r->start.lon - r->end.lon, 2)) * 1000;
}

void gps_simulation(int num_routes, Route *routes) {
    srand(time(NULL));
    for (int i = 0; i < num_routes; i++) {
        rand_route(&routes[i]);
    }
}

int main() {
    int num_routes;
    printf("Enter the number of routes to simulate: ");
    scanf("%d", &num_routes);

    Route *routes = malloc(num_routes * sizeof(Route));
    gps_simulation(num_routes, routes);

    for (int i = 0; i < num_routes; i++) {
        printf("Route %d: ", i + 1);
        printf("Start: %.2f°N %.2f°E\n", routes[i].start.lat, routes[i].start.lon);
        printf("End: %.2f°N %.2f°E\n", routes[i].end.lat, routes[i].end.lon);
        printf("Distance: %.2f km\n\n", routes[i].distance / 1000);
    }

    free(routes);
    return 0;
}