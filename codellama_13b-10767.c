//Code Llama-13B DATASET v1.0 Category: Traffic Flow Simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 100
#define MAX_LANES 5

struct car {
    int lane;
    int speed;
    int time;
};

int main() {
    struct car cars[MAX_CARS];
    int lanes[MAX_LANES];

    // Initialize the cars and lanes
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].lane = rand() % MAX_LANES;
        cars[i].speed = rand() % 100;
        cars[i].time = 0;
    }
    for (int i = 0; i < MAX_LANES; i++) {
        lanes[i] = 0;
    }

    // Simulate the traffic flow
    for (int i = 0; i < 1000; i++) {
        // Update the cars' positions
        for (int j = 0; j < MAX_CARS; j++) {
            cars[j].time++;
            if (cars[j].time % 2 == 0) {
                cars[j].lane = (cars[j].lane + 1) % MAX_LANES;
            }
        }

        // Update the lanes' occupancy
        for (int j = 0; j < MAX_LANES; j++) {
            lanes[j] = 0;
            for (int k = 0; k < MAX_CARS; k++) {
                if (cars[k].lane == j) {
                    lanes[j]++;
                }
            }
        }

        // Print the current state of the traffic flow
        printf("Lanes: ");
        for (int j = 0; j < MAX_LANES; j++) {
            printf("%d ", lanes[j]);
        }
        printf("\n");
    }

    return 0;
}