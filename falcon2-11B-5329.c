//Falcon2-11B DATASET v1.0 Category: Traffic Flow Simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0));

    int num_cars = 1000;
    int max_speed = 60;
    int max_capacity = 8;
    int num_lanes = 4;
    int num_intersections = 3;
    int intersection_distance = 500;

    int cars[num_cars];
    int lanes[num_lanes];
    int intersections[num_intersections];

    for (int i = 0; i < num_cars; i++) {
        cars[i] = rand() % max_speed + 1;
    }

    for (int i = 0; i < num_lanes; i++) {
        lanes[i] = rand() % max_capacity + 1;
    }

    for (int i = 0; i < num_intersections; i++) {
        intersections[i] = rand() % intersection_distance + 1;
    }

    // Simulate traffic flow
    for (int t = 0; t < 3600; t++) {
        printf("Time: %d\n", t);
        for (int i = 0; i < num_cars; i++) {
            if (cars[i] > 0 && cars[i] <= lanes[i % num_lanes]) {
                cars[i] -= 1;
            } else {
                cars[i] = 0;
            }
        }
        for (int i = 0; i < num_intersections; i++) {
            if (cars[i + num_cars] > 0 && cars[i + num_cars] <= lanes[i % num_lanes]) {
                cars[i + num_cars] -= 1;
            } else {
                cars[i + num_cars] = 0;
            }
        }
        printf("Cars: %d %d %d\n", cars[0], cars[num_cars - 1], cars[num_cars]);
        printf("Lanes: %d %d %d\n", lanes[0], lanes[num_lanes - 1], lanes[num_lanes]);
        printf("Intersections: %d %d %d\n", intersections[0], intersections[num_intersections - 1], intersections[num_intersections]);
        printf("-------------------\n");
    }

    return 0;
}