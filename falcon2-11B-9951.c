//Falcon2-11B DATASET v1.0 Category: Traffic Flow Simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define NUM_CARS 1000
#define NUM_ROADS 100
#define ROAD_LENGTH 1000

int main() {
    int i, j, k, m;
    int cars[NUM_CARS], roads[NUM_ROADS], speed[NUM_ROADS];
    int start[NUM_ROADS], end[NUM_ROADS];

    srand(time(NULL));

    for (i = 0; i < NUM_ROADS; i++) {
        start[i] = (rand() % ROAD_LENGTH) + 1;
        end[i] = start[i] + (rand() % ROAD_LENGTH);
    }

    for (i = 0; i < NUM_CARS; i++) {
        cars[i] = rand() % NUM_ROADS;
    }

    for (i = 0; i < NUM_ROADS; i++) {
        speed[i] = (rand() % 10) + 1;
    }

    for (i = 0; i < NUM_CARS; i++) {
        printf("Car %d started on road %d at position %d\n", i + 1, cars[i], start[cars[i]]);
        printf("Car %d is traveling at speed %d\n", i + 1, speed[cars[i]]);
    }

    for (j = 0; j < NUM_ROADS; j++) {
        for (k = start[j]; k <= end[j]; k++) {
            printf("Road %d at position %d is occupied\n", j + 1, k);
        }
    }

    for (i = 0; i < NUM_CARS; i++) {
        while (start[cars[i]]!= end[cars[i]]) {
            printf("Car %d moved from road %d at position %d to road %d at position %d\n", i + 1, cars[i], start[cars[i]], cars[i], end[cars[i]]);
            start[cars[i]]++;
            if (start[cars[i]] > end[cars[i]]) {
                start[cars[i]] = end[cars[i]];
            }
        }
    }

    return 0;
}