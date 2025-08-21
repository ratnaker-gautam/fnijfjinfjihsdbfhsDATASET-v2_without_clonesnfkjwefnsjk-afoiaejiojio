//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_LANES 3
#define NUM_CARS 100
#define MAX_SPEED 10
#define MIN_SPEED 5

typedef struct car {
    int lane;
    int speed;
} car;

car cars[NUM_CARS];

void init_cars() {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].lane = rand() % NUM_LANES;
        cars[i].speed = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
    }
}

void update_cars() {
    for (int i = 0; i < NUM_CARS; i++) {
        // Accelerate or decelerate
        if (rand() % 100 < 10) {
            cars[i].speed += (rand() % 3) - 1;
        }

        // Stay in lane or change lanes
        if (rand() % 100 < 10) {
            int new_lane = rand() % NUM_LANES;
            if (new_lane != cars[i].lane) {
                cars[i].lane = new_lane;
            }
        }

        // Move forward
        cars[i].speed += rand() % 3 - 1;
    }
}

void display_cars() {
    for (int i = 0; i < NUM_CARS; i++) {
        printf("Car %d: lane %d, speed %d\n", i, cars[i].lane, cars[i].speed);
    }
}

int main() {
    srand(time(NULL));

    init_cars();

    for (int i = 0; i < 100; i++) {
        update_cars();
        display_cars();
    }

    return 0;
}