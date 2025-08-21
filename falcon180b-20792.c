//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITIES 100
#define MAX_ROUTES 10000

typedef struct {
    int id;
    double lat, lon;
    char name[50];
} City;

typedef struct {
    int src, dest;
    double distance;
} Route;

City cities[MAX_CITIES];
Route routes[MAX_ROUTES];
int num_cities = 0, num_routes = 0;

void generate_random_city() {
    City city;
    city.id = num_cities++;
    city.lat = rand() % 180 - 90;
    city.lon = rand() % 360 - 180;
    sprintf(city.name, "City %d", city.id);
    cities[city.id] = city;
}

void generate_random_routes() {
    int i, j;
    for (i = 0; i < num_cities - 1; i++) {
        for (j = i + 1; j < num_cities; j++) {
            Route route;
            route.src = i;
            route.dest = j;
            route.distance = hypot(cities[i].lon - cities[j].lon, cities[i].lat - cities[j].lat);
            routes[num_routes++] = route;
        }
    }
}

int main() {
    srand(time(NULL));

    int i;
    for (i = 0; i < MAX_CITIES; i++) {
        generate_random_city();
    }

    generate_random_routes();

    printf("Number of cities: %d\n", num_cities);
    printf("Number of routes: %d\n", num_routes);

    return 0;
}