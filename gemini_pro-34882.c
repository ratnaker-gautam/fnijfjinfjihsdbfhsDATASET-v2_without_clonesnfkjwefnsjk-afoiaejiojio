//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define CAR_COUNT 100
#define ROAD_LENGTH 1000
#define ROAD_WIDTH 10
#define MAX_SPEED 10
#define MIN_SPEED 1

typedef struct {
    double x;
    double y;
    double speed;
    double direction;
} Car;

Car cars[CAR_COUNT];

void initCars() {
    for (int i = 0; i < CAR_COUNT; i++) {
        cars[i].x = rand() % ROAD_LENGTH;
        cars[i].y = rand() % ROAD_WIDTH;
        cars[i].speed = rand() % (MAX_SPEED - MIN_SPEED) + MIN_SPEED;
        cars[i].direction = rand() % 360;
    }
}

void updateCars() {
    for (int i = 0; i < CAR_COUNT; i++) {
        cars[i].x += cars[i].speed * cos(cars[i].direction * M_PI / 180);
        cars[i].y += cars[i].speed * sin(cars[i].direction * M_PI / 180);

        // Check if the car has reached the end of the road
        if (cars[i].x > ROAD_LENGTH) {
            cars[i].x = 0;
        } else if (cars[i].x < 0) {
            cars[i].x = ROAD_LENGTH;
        }

        // Check if the car has reached the edge of the road
        if (cars[i].y > ROAD_WIDTH) {
            cars[i].y = 0;
        } else if (cars[i].y < 0) {
            cars[i].y = ROAD_WIDTH;
        }
    }
}

void drawCars() {
    for (int i = 0; i < CAR_COUNT; i++) {
        printf("Car %d: (%.2f, %.2f)\n", i, cars[i].x, cars[i].y);
    }
}

int main() {
    initCars();

    for (int i = 0; i < 1000; i++) {
        updateCars();
        drawCars();
    }

    return 0;
}