//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 10

typedef struct Car {
    int position;
    int direction;
    int speed;
} Car;

void simulateTrafficFlow(Car cars[], int numCars) {
    srand(time(NULL));

    for (int i = 0; i < numCars; i++) {
        cars[i].position = rand() % 100;
        cars[i].direction = rand() % 2;
        cars[i].speed = rand() % 5 + 1;
    }

    for (int t = 0; t < 1000; t++) {
        for (int i = 0; i < numCars; i++) {
            cars[i].position += cars[i].speed * t * cars[i].direction;
            if (cars[i].position < 0) {
                cars[i].position = 0;
            } else if (cars[i].position > 100) {
                cars[i].position = 100;
            }
        }

        // Collision detection
        for (int i = 0; i < numCars; i++) {
            for (int j = i + 1; j < numCars; j++) {
                if (cars[i].position == cars[j].position) {
                    printf("Collision!\n");
                    exit(1);
                }
            }
        }

        // Print the traffic flow
        for (int i = 0; i < numCars; i++) {
            printf("Car %d: position %d, direction %d, speed %d\n", i + 1, cars[i].position, cars[i].direction, cars[i].speed);
        }

        printf("\n");
    }
}

int main() {
    Car cars[MAX_CARS];
    simulateTrafficFlow(cars, MAX_CARS);

    return 0;
}