//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 100
#define MAX_CARS 1000
#define MAX_INTERSECTIONS 50

typedef struct {
    int x, y;
    int speed;
    int direction;
} Car;

typedef struct {
    int num_cars;
    Car cars[MAX_CARS];
} Road;

typedef struct {
    int num_roads;
    Road roads[MAX_ROADS];
} Intersection;

void init_road(Road *road, int num_cars) {
    road->num_cars = num_cars;
    for (int i = 0; i < num_cars; i++) {
        road->cars[i].x = i * 10;
        road->cars[i].y = 0;
        road->cars[i].speed = 10;
        road->cars[i].direction = 1;
    }
}

void update_road(Road *road, int dt) {
    for (int i = 0; i < road->num_cars; i++) {
        road->cars[i].x += road->cars[i].speed * road->cars[i].direction * dt;
        if (road->cars[i].x >= 1000) {
            road->cars[i].x = 0;
            road->cars[i].y += 10;
        }
    }
}

void init_intersection(Intersection *intersection, int num_roads, Road roads[MAX_ROADS]) {
    intersection->num_roads = num_roads;
    for (int i = 0; i < num_roads; i++) {
        intersection->roads[i] = roads[i];
    }
}

void update_intersection(Intersection *intersection, int dt) {
    for (int i = 0; i < intersection->num_roads; i++) {
        update_road(&intersection->roads[i], dt);
    }
}

int main() {
    srand(time(NULL));

    Road roads[MAX_ROADS];
    init_road(roads, 10);

    Intersection intersections[MAX_INTERSECTIONS];
    for (int i = 0; i < MAX_INTERSECTIONS; i++) {
        int num_roads = rand() % 4 + 2;
        Intersection *intersection = &intersections[i];
        init_intersection(intersection, num_roads, roads);
    }

    while (1) {
        for (int i = 0; i < MAX_INTERSECTIONS; i++) {
            update_intersection(&intersections[i], 10);
        }
    }

    return 0;
}