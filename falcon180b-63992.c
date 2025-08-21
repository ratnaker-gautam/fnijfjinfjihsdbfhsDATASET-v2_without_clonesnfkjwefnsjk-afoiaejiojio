//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITIES 100
#define MAX_ROUTES 1000
#define MAX_PATH 1000

typedef struct city {
    char name[50];
    double lat, lon;
} City;

typedef struct route {
    int num_cities;
    City cities[MAX_CITIES];
} Route;

typedef struct path {
    int num_routes;
    Route routes[MAX_ROUTES];
} Path;

void generate_random_city(City *city) {
    city->lat = (double)rand() / RAND_MAX * 180 - 90;
    city->lon = (double)rand() / RAND_MAX * 360 - 180;
    sprintf(city->name, "City %d", rand() % 1000);
}

int compare_cities(const void *a, const void *b) {
    const City *city1 = a;
    const City *city2 = b;
    double dist1 = hypot(city1->lat - city2->lat, city1->lon - city2->lon);
    double dist2 = hypot(city2->lat - city1->lat, city2->lon - city1->lon);
    return dist1 < dist2? -1 : dist1 > dist2? 1 : 0;
}

void generate_random_route(Route *route) {
    route->num_cities = rand() % (MAX_CITIES - 2) + 2;
    for (int i = 0; i < route->num_cities; i++) {
        City city;
        generate_random_city(&city);
        route->cities[i] = city;
    }
}

void generate_random_path(Path *path) {
    path->num_routes = rand() % (MAX_ROUTES - 1) + 1;
    for (int i = 0; i < path->num_routes; i++) {
        Route route;
        generate_random_route(&route);
        path->routes[i] = route;
    }
}

void print_city(const City *city) {
    printf("%.2f, %.2f: %s\n", city->lat, city->lon, city->name);
}

void print_route(const Route *route) {
    printf("Route %d:\n", route->num_cities);
    for (int i = 0; i < route->num_cities; i++) {
        print_city(&route->cities[i]);
    }
}

void print_path(const Path *path) {
    printf("Path with %d routes:\n", path->num_routes);
    for (int i = 0; i < path->num_routes; i++) {
        print_route(&path->routes[i]);
    }
}

int main() {
    srand(time(NULL));

    Path path;
    generate_random_path(&path);

    print_path(&path);

    return 0;
}