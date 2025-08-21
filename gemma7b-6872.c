//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: energetic
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define MAX_CARS 10
#define MAX_LANE 3

typedef struct Car {
    int lane;
    int position;
    int speed;
} Car;

void simulateTrafficFlow() {
    srand(time(NULL));

    Car cars[MAX_CARS];
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].lane = rand() % MAX_LANE;
        cars[i].position = rand() % 100;
        cars[i].speed = rand() % 5 + 1;
    }

    // Move the cars
    for (int t = 0; t < 1000; t++) {
        for (int i = 0; i < MAX_CARS; i++) {
            cars[i].position += cars[i].speed;

            // Change lanes
            if (cars[i].lane != rand() % MAX_LANE) {
                cars[i].lane = rand() % MAX_LANE;
            }

            // Crash detection
            for (int j = 0; j < MAX_CARS; j++) {
                if (i != j && cars[i].position == cars[j].position) {
                    printf("Crash!\n");
                    exit(0);
                }
            }
        }

        // Print the traffic flow
        for (int i = 0; i < MAX_CARS; i++) {
            printf("Car %d: Lane %d, Position %d, Speed %d\n", i, cars[i].lane, cars[i].position, cars[i].speed);
        }

        // Sleep for a while
        sleep(1);
    }
}

int main() {
    simulateTrafficFlow();

    return 0;
}