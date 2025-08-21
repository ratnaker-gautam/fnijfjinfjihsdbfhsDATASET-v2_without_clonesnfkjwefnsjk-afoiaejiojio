//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: shocked
#include <stdlib.h>
#include <time.h>

#define NUM_LANE 3
#define NUM_CARS 10

typedef struct Car {
    int lane;
    int speed;
    int position;
    int direction;
} Car;

Car cars[NUM_CARS];

void simulateTrafficFlow() {
    int i, j;
    time_t t;

    // Initialize cars
    for (i = 0; i < NUM_CARS; i++) {
        cars[i].lane = rand() % NUM_LANE;
        cars[i].speed = rand() % 5 + 1;
        cars[i].position = rand() % 1000;
        cars[i].direction = rand() % 2;
    }

    // Simulate traffic flow
    t = time(NULL);
    while (time(NULL) - t < 10) {
        for (i = 0; i < NUM_CARS; i++) {
            // Update car position
            cars[i].position += cars[i].speed * time(NULL) - t;

            // Change lane if necessary
            if (cars[i].direction == 0) {
                if (cars[i].lane != rand() % NUM_LANE) {
                    cars[i].lane = rand() % NUM_LANE;
                }
            }

            // Crash if collision occurs
            for (j = 0; j < NUM_CARS; j++) {
                if (i != j && cars[i].position == cars[j].position) {
                    printf("Crash!\n");
                    exit(0);
                }
            }
        }

        // Update time
        t = time(NULL);
    }

    // Print final positions
    for (i = 0; i < NUM_CARS; i++) {
        printf("Car %d position: %d\n", i, cars[i].position);
    }
}

int main() {
    simulateTrafficFlow();

    return 0;
}