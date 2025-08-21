//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: sophisticated
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 10
#define MAX_LANE 3

typedef struct Car {
    int x, y, speed, direction;
} Car;

void simulateTrafficFlow(Car cars[], int numCars) {
    srand(time(NULL));

    for (int i = 0; i < numCars; i++) {
        cars[i].x = rand() % MAX_LANE;
        cars[i].y = rand() % MAX_LANE;
        cars[i].speed = rand() % 5 + 1;
        cars[i].direction = rand() % 4;
    }

    for (int t = 0; t < 1000; t++) {
        for (int i = 0; i < numCars; i++) {
            switch (cars[i].direction) {
                case 0:
                    cars[i].x++;
                    break;
                case 1:
                    cars[i].x--;
                    break;
                case 2:
                    cars[i].y++;
                    break;
                case 3:
                    cars[i].y--;
                    break;
            }

            if (cars[i].x >= MAX_LANE || cars[i].x < 0) {
                cars[i].direction = (cars[i].direction + 1) % 4;
            }

            if (cars[i].y >= MAX_LANE || cars[i].y < 0) {
                cars[i].direction = (cars[i].direction + 1) % 4;
            }
        }

        // Pause for a bit
        sleep(1);
    }
}

int main() {
    Car cars[MAX_CARS];
    simulateTrafficFlow(cars, MAX_CARS);

    return 0;
}