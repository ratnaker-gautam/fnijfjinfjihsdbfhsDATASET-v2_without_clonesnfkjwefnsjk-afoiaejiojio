//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265359
#define EARTH_RADIUS 6371
#define MAX_POINTS 100
#define MAX_ROUTES 20

typedef struct {
    double latitude;
    double longitude;
    double elevation;
} Point;

typedef struct {
    int num_points;
    Point points[MAX_POINTS];
    int num_routes;
    Point routes[MAX_ROUTES];
} Map;

void init_map(Map *map) {
    srand(time(NULL));
    map->num_points = rand() % MAX_POINTS + 1;
    map->num_routes = rand() % MAX_ROUTES + 1;
    for (int i = 0; i < map->num_points; i++) {
        map->points[i].latitude = rand() % 180 - 90;
        map->points[i].longitude = rand() % 360 - 180;
        map->points[i].elevation = rand() % 1000;
    }
    for (int i = 0; i < map->num_routes; i++) {
        map->routes[i].latitude = rand() % 180 - 90;
        map->routes[i].longitude = rand() % 360 - 180;
        map->routes[i].elevation = rand() % 1000;
    }
}

void print_map(Map *map) {
    printf("Map:\n");
    printf("Num Points: %d\n", map->num_points);
    for (int i = 0; i < map->num_points; i++) {
        printf("Point %d: (%lf, %lf, %d)\n", i+1, map->points[i].latitude, map->points[i].longitude, map->points[i].elevation);
    }
    printf("Num Routes: %d\n", map->num_routes);
    for (int i = 0; i < map->num_routes; i++) {
        printf("Route %d: (%lf, %lf, %d)\n", i+1, map->routes[i].latitude, map->routes[i].longitude, map->routes[i].elevation);
    }
}

double distance(double lat1, double lon1, double lat2, double lon2) {
    double dLat = lat2 - lat1;
    double dLon = lon2 - lon1;
    double a = sin(dLat/2) * sin(dLat/2) + cos(lat1) * cos(lat2) * sin(dLon/2) * sin(dLon/2);
    double c = 2 * atan2(sqrt(a), sqrt(1-a));
    return EARTH_RADIUS * c;
}

int main() {
    Map map;
    init_map(&map);
    print_map(&map);
    return 0;
}