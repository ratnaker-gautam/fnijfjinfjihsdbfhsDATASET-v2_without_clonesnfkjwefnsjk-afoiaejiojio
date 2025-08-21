//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: funny
#include <stdlib.h>
#include <stdio.h>

#define NUM_LANE 3
#define NUM_CARS 5

typedef struct Car {
    int lane;
    int position;
    int speed;
    int direction;
} Car;

Car cars[NUM_CARS];

void simulateTrafficFlow() {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].position++;

        // Change lane if necessary
        if (cars[i].speed % 2 == 0) {
            cars[i].lane++;
            if (cars[i].lane == NUM_LANE) {
                cars[i].lane = 0;
            }
        }

        // Move forward if not at a stop
        if (cars[i].speed > 0) {
            switch (cars[i].direction) {
                case 1:
                    cars[i].position++;
                    break;
                case 2:
                    cars[i].position--;
                    break;
                case 3:
                    cars[i].position++;
                    break;
                case 4:
                    cars[i].position--;
                    break;
            }
        }

        // Print car's position
        printf("Car %d is in lane %d, position %d\n", i + 1, cars[i].lane, cars[i].position);
    }
}

int main() {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].lane = rand() % NUM_LANE;
        cars[i].position = rand() % 10;
        cars[i].speed = rand() % 3 + 1;
        cars[i].direction = rand() % 4 + 1;
    }

    simulateTrafficFlow();

    return 0;
}