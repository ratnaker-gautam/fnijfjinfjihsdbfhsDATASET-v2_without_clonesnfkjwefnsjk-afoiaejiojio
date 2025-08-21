//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 10
#define MAX_LANE 3

typedef struct Car {
    int x, y, speed, direction, lane;
} Car;

Car cars[MAX_CARS];

void initialize_cars() {
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].x = 0;
        cars[i].y = 0;
        cars[i].speed = 1;
        cars[i].direction = 1;
        cars[i].lane = 1;
    }
}

void simulate_traffic_flow() {
    time_t t = time(NULL);
    int elapsed_time = 0;

    while (elapsed_time < 100) {
        for (int i = 0; i < MAX_CARS; i++) {
            // Update car position
            cars[i].x += cars[i].speed * cos(cars[i].direction) * elapsed_time / 1000.0;
            cars[i].y += cars[i].speed * sin(cars[i].direction) * elapsed_time / 1000.0;

            // Change lane if necessary
            if (cars[i].lane != 1 && cars[i].lane != 2 && cars[i].lane != 3) {
                int new_lane = rand() % 3 + 1;
                if (new_lane != cars[i].lane) {
                    cars[i].lane = new_lane;
                }
            }
        }

        elapsed_time = time(NULL) - t;
        t = time(NULL);
    }
}

int main() {
    initialize_cars();
    simulate_traffic_flow();

    return 0;
}