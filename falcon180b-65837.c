//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 100
#define MAX_CARS 1000

struct road {
    int length;
    int speed_limit;
    int num_cars;
};

struct car {
    int speed;
    int position;
    int destination;
};

int main() {
    srand(time(NULL));

    struct road roads[MAX_ROADS];
    int num_roads = 0;

    struct car cars[MAX_CARS];
    int num_cars = 0;

    int i, j;

    // Generate random roads
    for (i = 0; i < MAX_ROADS; i++) {
        roads[i].length = rand() % 100 + 1;
        roads[i].speed_limit = rand() % 101;
        roads[i].num_cars = 0;

        if (roads[i].length > 0 && roads[i].speed_limit > 0) {
            num_roads++;
        }
    }

    // Generate random cars
    for (i = 0; i < MAX_CARS; i++) {
        cars[i].speed = rand() % 101;
        cars[i].position = 0;
        cars[i].destination = rand() % num_roads;

        if (roads[cars[i].destination].length > 0 && roads[cars[i].destination].speed_limit > 0) {
            num_cars++;
        }
    }

    // Simulate traffic flow
    for (i = 0; i < 1000; i++) {
        for (j = 0; j < num_cars; j++) {
            if (cars[j].position < roads[cars[j].destination].length) {
                cars[j].position++;
            } else {
                cars[j].position = 0;
                cars[j].destination = rand() % num_roads;
            }

            if (roads[cars[j].destination].num_cars >= roads[cars[j].destination].length) {
                roads[cars[j].destination].num_cars--;
            } else {
                roads[cars[j].destination].num_cars++;
            }
        }
    }

    // Print results
    printf("Number of roads: %d\n", num_roads);
    printf("Number of cars: %d\n", num_cars);

    return 0;
}