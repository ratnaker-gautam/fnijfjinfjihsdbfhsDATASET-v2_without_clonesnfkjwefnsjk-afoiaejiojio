//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Donald Knuth
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define MAX_CARS 10
#define MAX_ROAD_LENGTH 100

typedef struct Car {
    int position;
    int direction;
    int speed;
} Car;

Car cars[MAX_CARS];

void initializeCars() {
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].position = rand() % MAX_ROAD_LENGTH;
        cars[i].direction = rand() % 2;
        cars[i].speed = rand() % 5 + 1;
    }
}

void simulateTrafficFlow() {
    for (int t = 0; t < 1000; t++) {
        for (int i = 0; i < MAX_CARS; i++) {
            switch (cars[i].direction) {
                case 0:
                    cars[i].position++;
                    if (cars[i].position == MAX_ROAD_LENGTH) {
                        cars[i].direction = 1;
                    }
                    break;
                case 1:
                    cars[i].position--;
                    if (cars[i].position == 0) {
                        cars[i].direction = 0;
                    }
                    break;
            }
            cars[i].speed--;
            if (cars[i].speed == 0) {
                cars[i].speed = rand() % 5 + 1;
            }
        }
    }
}

int main() {
    initializeCars();
    simulateTrafficFlow();

    return 0;
}