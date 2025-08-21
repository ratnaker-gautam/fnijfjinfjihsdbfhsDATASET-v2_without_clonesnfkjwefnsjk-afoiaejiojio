//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>

#define MAX_CARS 10

typedef struct Car {
    int position;
    int speed;
    int direction;
} Car;

void simulateTrafficFlow() {
    Car cars[MAX_CARS];

    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].position = rand() % 100;
        cars[i].speed = rand() % 5;
        cars[i].direction = rand() % 2;
    }

    for (int t = 0; t < 1000; t++) {
        for (int i = 0; i < MAX_CARS; i++) {
            switch (cars[i].direction) {
                case 0:
                    cars[i].position++;
                    break;
                case 1:
                    cars[i].position--;
                    break;
            }

            if (cars[i].position > 99) {
                cars[i].position = 0;
            } else if (cars[i].position < 0) {
                cars[i].position = 99;
            }
        }

        printf("Time: %d\n", t);
        for (int i = 0; i < MAX_CARS; i++) {
            printf("Car %d: Position: %d, Speed: %d, Direction: %d\n", i, cars[i].position, cars[i].speed, cars[i].direction);
        }
        printf("\n");
    }
}

int main() {
    simulateTrafficFlow();

    return 0;
}