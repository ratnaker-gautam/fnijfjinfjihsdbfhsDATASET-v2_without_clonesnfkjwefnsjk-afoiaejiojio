//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: expert-level
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define MAX_CARS 10
#define MAX_LANE 3

typedef struct car {
    int lane;
    int speed;
    int position;
} car;

void move_cars(car *cars) {
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].position += cars[i].speed;

        if (cars[i].position >= MAX_LANE - 1) {
            cars[i].position = MAX_LANE - 1;
            cars[i].speed = 0;
        } else if (cars[i].position <= 0) {
            cars[i].position = 0;
            cars[i].speed = 0;
        }
    }
}

int main() {
    car cars[MAX_CARS];

    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].lane = rand() % MAX_LANE;
        cars[i].speed = rand() % 5 + 1;
        cars[i].position = rand() % MAX_LANE;
    }

    time_t start_time = time(NULL);

    while (time(NULL) - start_time < 10) {
        move_cars(cars);

        for (int i = 0; i < MAX_CARS; i++) {
            printf("Car %d: Lane %d, Position %d, Speed %d\n", i, cars[i].lane, cars[i].position, cars[i].speed);
        }

        printf("\n");

        sleep(1);
    }

    return 0;
}