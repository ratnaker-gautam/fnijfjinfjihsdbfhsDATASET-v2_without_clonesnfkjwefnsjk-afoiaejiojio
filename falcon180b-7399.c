//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 10
#define MAX_CARS 100
#define MAX_INTERSECTIONS 20
#define MAX_LIGHTS 30

typedef struct {
    int num_roads;
    int road_lengths[MAX_ROADS];
    int road_speeds[MAX_ROADS];
    int num_intersections;
    int intersection_lights[MAX_INTERSECTIONS];
} Map;

typedef struct {
    int id;
    int road;
    int speed;
    int pos;
} Car;

int create_map(Map *map) {
    map->num_roads = rand() % MAX_ROADS + 1;
    for (int i = 0; i < map->num_roads; i++) {
        map->road_lengths[i] = rand() % 100 + 1;
        map->road_speeds[i] = rand() % 100 + 1;
    }
    map->num_intersections = rand() % MAX_INTERSECTIONS + 1;
    for (int i = 0; i < map->num_intersections; i++) {
        map->intersection_lights[i] = rand() % MAX_LIGHTS + 1;
    }
    return 0;
}

int create_car(Car *car, Map *map) {
    car->id = rand() % MAX_CARS + 1;
    car->road = rand() % map->num_roads;
    car->speed = map->road_speeds[car->road];
    car->pos = 0;
    return 0;
}

int move_car(Car *car, Map *map) {
    if (car->pos >= map->road_lengths[car->road]) {
        car->pos = 0;
    } else {
        car->pos++;
    }
    return 0;
}

int main() {
    srand(time(NULL));

    Map map;
    create_map(&map);

    Car cars[MAX_CARS];
    for (int i = 0; i < MAX_CARS; i++) {
        create_car(&cars[i], &map);
    }

    while (1) {
        for (int i = 0; i < MAX_CARS; i++) {
            move_car(&cars[i], &map);
        }
    }

    return 0;
}