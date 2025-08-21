//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARS 100
#define ROAD_LENGTH 1000
#define MAX_SPEED 10

typedef struct car {
    int position;
    int speed;
} car;

void initialize_cars(car *cars) {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].position = rand() % ROAD_LENGTH;
        cars[i].speed = rand() % MAX_SPEED;
    }
}

void update_cars(car *cars) {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].position += cars[i].speed;

        if (cars[i].position > ROAD_LENGTH) {
            cars[i].position -= ROAD_LENGTH;
        }
    }
}

void check_collisions(car *cars) {
    for (int i = 0; i < NUM_CARS; i++) {
        for (int j = i + 1; j < NUM_CARS; j++) {
            if (cars[i].position == cars[j].position) {
                cars[i].speed = 0;
                cars[j].speed = 0;
            }
        }
    }
}

void print_cars(car *cars) {
    for (int i = 0; i < NUM_CARS; i++) {
        printf("Car %d: position = %d, speed = %d\n", i, cars[i].position, cars[i].speed);
    }
}

int main() {
    srand(time(NULL));

    car cars[NUM_CARS];

    initialize_cars(cars);

    for (int i = 0; i < 1000; i++) {
        update_cars(cars);
        check_collisions(cars);
        print_cars(cars);
    }

    return 0;
}