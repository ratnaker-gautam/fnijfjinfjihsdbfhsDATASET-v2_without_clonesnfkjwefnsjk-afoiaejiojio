//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: puzzling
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

Car cars[MAX_CARS];

void initializeCars() {
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].lane = rand() % MAX_LANE;
        cars[i].position = rand() % 1000;
        cars[i].speed = rand() % 5;
    }
}

void simulateTrafficFlow() {
    for (int t = 0; t < 1000; t++) {
        for (int i = 0; i < MAX_CARS; i++) {
            cars[i].position += cars[i].speed;
            if (cars[i].position >= 1000) {
                cars[i].position = 0;
                cars[i].lane = rand() % MAX_LANE;
            }
        }

        // Collision detection
        for (int i = 0; i < MAX_CARS; i++) {
            for (int j = i + 1; j < MAX_CARS; j++) {
                if (cars[i].lane == cars[j].lane && cars[i].position == cars[j].position) {
                    // Collision!
                    printf("Collision!\n");
                    exit(0);
                }
            }
        }

        // Print car positions
        for (int i = 0; i < MAX_CARS; i++) {
            printf("Car %d: Lane %d, Position %d, Speed %d\n", i, cars[i].lane, cars[i].position, cars[i].speed);
        }

        // Sleep for a while
        sleep(1);
    }
}

int main() {
    initializeCars();
    simulateTrafficFlow();
    return 0;
}