//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITIES 100
#define MAX_ROUTES 1000
#define INF 9999

typedef struct {
    int id;
    int x, y;
} City;

typedef struct {
    int from, to;
    int distance;
} Route;

int num_cities, num_routes;
City cities[MAX_CITIES];
Route routes[MAX_ROUTES];

void init_cities() {
    srand(time(NULL));
    for (int i = 0; i < num_cities; i++) {
        cities[i].x = rand() % 100;
        cities[i].y = rand() % 100;
        cities[i].id = i;
    }
}

void init_routes() {
    for (int i = 0; i < num_routes; i++) {
        int from = rand() % num_cities;
        int to = rand() % num_cities;
        int distance = abs(cities[from].x - cities[to].x) + abs(cities[from].y - cities[to].y);
        routes[i].from = from;
        routes[i].to = to;
        routes[i].distance = distance;
    }
}

void print_route(int route_id) {
    printf("Route %d: ", route_id);
    for (int i = 0; i < num_cities; i++) {
        if (routes[route_id].from == i || routes[route_id].to == i) {
            printf("%d ", i);
        }
    }
    printf("\n");
}

int main() {
    num_cities = 5;
    num_routes = 10;

    init_cities();
    init_routes();

    for (int i = 0; i < num_routes; i++) {
        print_route(i);
    }

    return 0;
}