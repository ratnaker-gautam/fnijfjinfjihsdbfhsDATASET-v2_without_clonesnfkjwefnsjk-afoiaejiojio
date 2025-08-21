//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: intelligent
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 10
#define ROAD_LENGTH 100

typedef struct Car {
    int x, y, direction, speed;
} Car;

Car cars[MAX_CARS];

void simulateTrafficFlow() {
    int i, j;
    for (i = 0; i < MAX_CARS; i++) {
        cars[i].x++;
        switch (cars[i].direction) {
            case 0:
                if (cars[i].x >= ROAD_LENGTH) {
                    cars[i].x = 0;
                    cars[i].direction = 1;
                }
                break;
            case 1:
                if (cars[i].x <= 0) {
                    cars[i].x = ROAD_LENGTH - 1;
                    cars[i].direction = 0;
                }
                break;
        }
    }

    for (j = 0; j < ROAD_LENGTH; j++) {
        for (i = 0; i < MAX_CARS; i++) {
            if (cars[i].x == j) {
                printf("Car %d is at position %d\n", i + 1, j);
            }
        }
    }
}

int main() {
    int seed = time(NULL);
    srand(seed);

    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].x = rand() % ROAD_LENGTH;
        cars[i].y = rand() % ROAD_LENGTH;
        cars[i].direction = rand() % 2;
        cars[i].speed = rand() % 5 + 1;
    }

    simulateTrafficFlow();

    return 0;
}