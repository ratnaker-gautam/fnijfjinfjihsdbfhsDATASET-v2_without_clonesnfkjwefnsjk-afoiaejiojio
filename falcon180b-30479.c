//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LANES 4
#define MAX_ROADS 10
#define MAX_VEHICLES 100
#define MAX_DELAY 3
#define MAX_SPEED 10

typedef struct {
    int id;
    int lane;
    int speed;
    int delay;
} Vehicle;

typedef struct {
    int num_lanes;
    int speed_limit;
} Road;

int main() {
    srand(time(NULL));

    Road roads[MAX_ROADS];
    Vehicle vehicles[MAX_VEHICLES];
    int num_vehicles = 0;
    int num_roads = 0;

    for (int i = 0; i < MAX_ROADS; i++) {
        roads[i].num_lanes = rand() % MAX_LANES + 1;
        roads[i].speed_limit = rand() % MAX_SPEED + 1;
        num_roads++;
    }

    for (int i = 0; i < MAX_VEHICLES; i++) {
        vehicles[i].id = i + 1;
        vehicles[i].lane = rand() % MAX_LANES;
        vehicles[i].speed = rand() % MAX_SPEED + 1;
        vehicles[i].delay = rand() % MAX_DELAY + 1;
        num_vehicles++;
    }

    printf("Welcome to the Medieval Traffic Flow Simulation!\n");
    printf("There are %d roads and %d vehicles in this simulation.\n", num_roads, num_vehicles);

    while (1) {
        for (int i = 0; i < num_roads; i++) {
            printf("Road %d has %d lanes and a speed limit of %d.\n", i + 1, roads[i].num_lanes, roads[i].speed_limit);
        }

        for (int i = 0; i < num_vehicles; i++) {
            printf("Vehicle %d is on lane %d, traveling at %d mph with a delay of %d seconds.\n", vehicles[i].id, vehicles[i].lane, vehicles[i].speed, vehicles[i].delay);
        }

        printf("\nPress enter to continue...\n");
        getchar();
    }

    return 0;
}