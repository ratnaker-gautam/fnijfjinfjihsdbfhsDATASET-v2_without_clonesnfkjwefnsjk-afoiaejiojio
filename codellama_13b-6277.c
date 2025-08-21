//Code Llama-13B DATASET v1.0 Category: Traffic Flow Simulation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_CARS 100
#define MAX_LANES 5
#define LANE_WIDTH 4
#define CAR_SPEED 10
#define CAR_SIZE 3

struct Car {
    int lane;
    int speed;
    int distance;
    int time;
};

void simulateTraffic(int numCars, int numLanes) {
    srand(time(NULL));

    struct Car cars[MAX_CARS];

    for (int i = 0; i < numCars; i++) {
        cars[i].lane = rand() % numLanes;
        cars[i].speed = CAR_SPEED;
        cars[i].distance = 0;
        cars[i].time = 0;
    }

    while (1) {
        for (int i = 0; i < numCars; i++) {
            cars[i].time++;
            cars[i].distance += cars[i].speed;
        }

        for (int i = 0; i < numLanes; i++) {
            for (int j = 0; j < numCars; j++) {
                if (cars[j].lane == i) {
                    printf("%d\t", cars[j].distance);
                }
            }
            printf("\n");
        }
    }
}

int main() {
    simulateTraffic(MAX_CARS, MAX_LANES);
    return 0;
}