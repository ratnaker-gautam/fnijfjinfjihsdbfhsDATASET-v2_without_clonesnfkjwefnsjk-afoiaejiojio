//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: lively
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 10

typedef struct Car {
    int position;
    int direction;
    int speed;
} Car;

Car cars[MAX_CARS];

void initializeCars() {
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].position = rand() % 10;
        cars[i].direction = rand() % 2;
        cars[i].speed = rand() % 5 + 1;
    }
}

void simulateTrafficFlow() {
    for (int t = 0; t < 100; t++) {
        for (int i = 0; i < MAX_CARS; i++) {
            switch (cars[i].direction) {
                case 0:
                    cars[i].position++;
                    break;
                case 1:
                    cars[i].position--;
                    break;
            }

            if (cars[i].position >= 10) {
                cars[i].direction = 1;
            }
            if (cars[i].position <= 0) {
                cars[i].direction = 0;
            }

            cars[i].speed--;
            if (cars[i].speed <= 0) {
                cars[i].speed = rand() % 5 + 1;
            }
        }

        // Print the traffic flow
        for (int i = 0; i < MAX_CARS; i++) {
            printf("Car %d: position %d, direction %d, speed %d\n", i, cars[i].position, cars[i].direction, cars[i].speed);
        }

        printf("\n");
    }
}

int main() {
    initializeCars();
    simulateTrafficFlow();

    return 0;
}