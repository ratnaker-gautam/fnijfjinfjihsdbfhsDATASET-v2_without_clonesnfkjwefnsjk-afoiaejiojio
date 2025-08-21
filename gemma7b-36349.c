//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: configurable
#include <stdlib.h>
#include <time.h>

#define NUM_LANE 3
#define NUM_CARS 10

typedef struct Car {
    int lane;
    int position;
    int speed;
} Car;

Car cars[NUM_CARS];

void initialize_cars() {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].lane = rand() % NUM_LANE;
        cars[i].position = rand() % 100;
        cars[i].speed = rand() % 5 + 1;
    }
}

void update_cars() {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].position += cars[i].speed;

        if (cars[i].position >= 100) {
            cars[i].position = 0;
        }

        if (cars[i].lane != rand() % NUM_LANE) {
            cars[i].lane = rand() % NUM_LANE;
        }
    }
}

void simulate_traffic() {
    initialize_cars();
    update_cars();

    // Display the traffic flow
    for (int i = 0; i < NUM_CARS; i++) {
        printf("Car %d: Lane %d, Position %d, Speed %d\n", i, cars[i].lane, cars[i].position, cars[i].speed);
    }
}

int main() {
    simulate_traffic();

    return 0;
}