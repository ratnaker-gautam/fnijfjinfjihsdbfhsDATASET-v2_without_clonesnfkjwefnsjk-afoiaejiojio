//Falcon2-11B DATASET v1.0 Category: Traffic Flow Simulation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 100
#define MAX_CARS 1000

int main(void) {
    int i, j, cars_on_road[MAX_ROADS];
    int cars_in_queue[MAX_ROADS];
    int cars_on_road_count, cars_in_queue_count;

    srand(time(NULL));

    // Initialize roads and cars
    for (i = 0; i < MAX_ROADS; i++) {
        cars_on_road[i] = 0;
        cars_in_queue[i] = 0;
    }

    cars_on_road_count = cars_in_queue_count = 0;

    while (1) {
        // Simulate traffic flow
        printf("Traffic flow simulation\n");

        // Add cars to roads
        for (i = 0; i < MAX_ROADS; i++) {
            cars_in_queue_count = cars_in_queue[i];
            if (cars_in_queue_count < MAX_CARS) {
                cars_in_queue[i]++;
                cars_on_road_count++;
                printf("Car %d added to road %d\n", cars_in_queue_count, i);
            } else {
                printf("Road %d is full\n", i);
            }
        }

        // Remove cars from roads
        for (i = 0; i < MAX_ROADS; i++) {
            cars_on_road_count = cars_on_road[i];
            if (cars_on_road_count > 0) {
                cars_on_road[i]--;
                printf("Car %d removed from road %d\n", cars_on_road_count, i);
            } else {
                printf("Road %d is empty\n", i);
            }
        }

        // Check if all roads are empty
        if (cars_on_road_count == 0) {
            printf("All roads are empty\n");
            break;
        }
    }

    return 0;
}