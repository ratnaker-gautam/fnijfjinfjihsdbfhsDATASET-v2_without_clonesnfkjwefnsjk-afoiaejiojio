//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define NUM_CARS 100
#define ROAD_LENGTH 1000
#define MAX_SPEED 10

typedef struct {
    int x;
    int y;
    int speed;
} Car;

Car cars[NUM_CARS];

void generate_cars() {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].x = rand() % ROAD_LENGTH;
        cars[i].y = rand() % 2;
        cars[i].speed = rand() % MAX_SPEED;
    }
}

void move_cars() {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].x += cars[i].speed;

        if (cars[i].x >= ROAD_LENGTH) {
            cars[i].x = 0;
        }
    }
}

void draw_cars() {
    for (int i = 0; i < NUM_CARS; i++) {
        printf("Car %d: (%d, %d)\n", i, cars[i].x, cars[i].y);
    }
}

int main() {
    srand(time(NULL));

    generate_cars();

    while (1) {
        move_cars();
        draw_cars();
    }

    return 0;
}