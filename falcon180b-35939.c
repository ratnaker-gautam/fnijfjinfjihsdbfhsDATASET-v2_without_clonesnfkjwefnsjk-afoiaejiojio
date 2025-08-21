//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITIES 10
#define MAX_ROADS 20

struct City {
    char name[20];
    int x, y;
    int id;
};

struct Road {
    int from, to;
    int weight;
};

struct City cities[MAX_CITIES];
struct Road roads[MAX_ROADS];

int num_cities, num_roads;

void init() {
    srand(time(NULL));
    num_cities = rand() % (MAX_CITIES - 1) + 2;
    num_roads = rand() % (MAX_ROADS - 1) + 2;

    for (int i = 0; i < num_cities; i++) {
        cities[i].id = i;
        cities[i].x = rand() % 100;
        cities[i].y = rand() % 100;
        sprintf(cities[i].name, "City %d", i + 1);
    }

    for (int i = 0; i < num_roads; i++) {
        int from = rand() % num_cities;
        int to = rand() % num_cities;
        while (from == to) {
            to = rand() % num_cities;
        }
        roads[i].from = from;
        roads[i].to = to;
        roads[i].weight = rand() % 100;
    }
}

void print_city(int id) {
    printf("City %d: (%d, %d)\n", id, cities[id].x, cities[id].y);
}

void print_road(int id) {
    printf("Road %d: From %d to %d with weight %d\n", id, roads[id].from, roads[id].to, roads[id].weight);
}

int main() {
    init();
    printf("Number of cities: %d\n", num_cities);
    for (int i = 0; i < num_cities; i++) {
        print_city(i);
    }
    printf("\nNumber of roads: %d\n", num_roads);
    for (int i = 0; i < num_roads; i++) {
        print_road(i);
    }
    return 0;
}