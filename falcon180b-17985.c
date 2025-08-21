//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_POINTS 100
#define MAX_ROUTES 50
#define MAX_ROUTE_LENGTH 20

typedef struct {
    char name[50];
    double latitude;
    double longitude;
} point_t;

typedef struct {
    int num_points;
    point_t points[MAX_POINTS];
} route_t;

route_t routes[MAX_ROUTES];
int num_routes = 0;

void add_point(double lat, double lon, char* name) {
    point_t point = {name, lat, lon};
    routes[num_routes].points[routes[num_routes].num_points++] = point;
}

void add_route() {
    num_routes++;
}

void print_routes() {
    printf("Number of routes: %d\n", num_routes);
    for (int i = 0; i < num_routes; i++) {
        printf("Route %d:\n", i + 1);
        printf("Number of points: %d\n", routes[i].num_points);
        for (int j = 0; j < routes[i].num_points; j++) {
            printf("Point %d: %s (%f, %f)\n", j + 1, routes[i].points[j].name, routes[i].points[j].latitude, routes[i].points[j].longitude);
        }
    }
}

int main() {
    srand(time(NULL));
    add_route();
    for (int i = 0; i < MAX_ROUTES; i++) {
        add_point(rand() % 180 - 90, rand() % 360 - 180, "Point ");
    }
    print_routes();
    return 0;
}