//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_CARS 100
#define MAX_SPEED 100
#define MAX_DISTANCE 1000

typedef struct {
    int id;
    int speed;
    int distance;
    int lane;
} car;

car cars[MAX_CARS];

void init_cars() {
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].id = i;
        cars[i].speed = rand() % MAX_SPEED;
        cars[i].distance = rand() % MAX_DISTANCE;
        cars[i].lane = rand() % 3;
    }
}

void move_cars() {
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].distance += cars[i].speed;
        if (cars[i].distance > MAX_DISTANCE) {
            cars[i].distance = 0;
        }
    }
}

void check_collisions() {
    for (int i = 0; i < MAX_CARS; i++) {
        for (int j = i + 1; j < MAX_CARS; j++) {
            if (cars[i].lane == cars[j].lane && abs(cars[i].distance - cars[j].distance) < 10) {
                printf("Collision between cars %d and %d!\n", cars[i].id, cars[j].id);
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init_cars();

    for (int i = 0; i < 1000; i++) {
        move_cars();
        check_collisions();
    }

    return 0;
}