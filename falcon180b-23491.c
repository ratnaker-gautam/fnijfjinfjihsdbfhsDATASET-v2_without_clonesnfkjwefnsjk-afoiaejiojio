//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITIES 100
#define MAX_ROUTES 1000
#define MAX_ROUTE_LENGTH 20

typedef struct {
    int id;
    double lat;
    double lon;
    char name[50];
} City;

typedef struct {
    int start;
    int end;
    int distance;
} Route;

City cities[MAX_CITIES];
Route routes[MAX_ROUTES];

int num_cities = 0;
int num_routes = 0;

void generate_random_city() {
    City city;
    city.id = num_cities++;
    city.lat = rand() % 180 - 90;
    city.lon = rand() % 360 - 180;
    sprintf(city.name, "City %d", city.id);
    printf("Generated city %s at (%f, %f)\n", city.name, city.lat, city.lon);
}

void generate_random_route() {
    int start, end;
    start = rand() % num_cities;
    end = rand() % num_cities;
    while (start == end) {
        end = rand() % num_cities;
    }
    Route route;
    route.start = start;
    route.end = end;
    route.distance = rand() % 100;
    routes[num_routes++] = route;
    printf("Generated route from %s to %s with distance %d\n", cities[start].name, cities[end].name, route.distance);
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_CITIES; i++) {
        generate_random_city();
    }

    for (int i = 0; i < MAX_ROUTES; i++) {
        generate_random_route();
    }

    return 0;
}