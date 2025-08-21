//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROADS 5
#define NUM_CARS 10
#define MAX_SPEED 10
#define MIN_SPEED 1
#define DELAY 50000 // Microseconds

int main(void) {
    int roads[NUM_ROADS];
    int cars[NUM_CARS];
    int i, j;

    srand(time(NULL));

    for (i = 0; i < NUM_ROADS; i++) {
        roads[i] = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
    }

    for (i = 0; i < NUM_CARS; i++) {
        cars[i] = rand() % NUM_ROADS;
    }

    while (1) {
        for (i = 0; i < NUM_ROADS; i++) {
            printf("%d ", roads[i]);
        }
        printf("\n");

        for (i = 0; i < NUM_CARS; i++) {
            if (cars[i] == 0) {
                int r = rand() % NUM_ROADS;
                while (roads[r] >= MAX_SPEED) {
                    r = rand() % NUM_ROADS;
                }
                cars[i] = r;
            }

            int r = cars[i];
            roads[r] += cars[i];

            if (roads[r] > MAX_SPEED) {
                roads[r] = MAX_SPEED;
            } else if (roads[r] < MIN_SPEED) {
                roads[r] = MIN_SPEED;
            }
        }

        for (i = 0; i < NUM_ROADS; i++) {
            printf("%d ", roads[i]);
        }
        printf("\n");

        for (i = 0; i < NUM_CARS; i++) {
            if (roads[cars[i]] == MAX_SPEED) {
                cars[i] = 0;
            }
        }

        usleep(DELAY);
    }

    return 0;
}