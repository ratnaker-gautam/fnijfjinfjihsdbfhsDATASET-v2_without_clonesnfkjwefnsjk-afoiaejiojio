//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: ultraprecise
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 10
#define MAX_LANE 3
#define MAX_SPEED 5

typedef struct Car {
    int x, y, speed, lane;
} Car;

void simulateTrafficFlow(Car cars[], int numCars) {
    for (int i = 0; i < numCars; i++) {
        cars[i].x++;
        switch (cars[i].lane) {
            case 0:
                if (cars[i].x >= MAX_LANE - 1) {
                    cars[i].lane = 1;
                }
                break;
            case 1:
                if (cars[i].x >= MAX_LANE - 1) {
                    cars[i].lane = 2;
                }
                break;
            case 2:
                if (cars[i].x >= MAX_LANE - 1) {
                    cars[i].lane = 0;
                }
                break;
        }
    }
}

int main() {
    srand(time(NULL));

    Car cars[MAX_CARS];
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].x = rand() % MAX_LANE;
        cars[i].y = rand() % MAX_SPEED;
        cars[i].lane = rand() % MAX_LANE;
        cars[i].speed = rand() % MAX_SPEED;
    }

    simulateTrafficFlow(cars, MAX_CARS);

    for (int i = 0; i < MAX_CARS; i++) {
        printf("Car %d: x = %d, y = %d, lane = %d, speed = %d\n", i, cars[i].x, cars[i].y, cars[i].lane, cars[i].speed);
    }

    return 0;
}