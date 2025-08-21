//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARS 100
#define ROAD_LENGTH 1000
#define MAX_SPEED 10

typedef struct {
    int position;
    int speed;
} car;

car cars[NUM_CARS];

void initialize_cars() {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].position = rand() % ROAD_LENGTH;
        cars[i].speed = rand() % MAX_SPEED;
    }
}

void update_cars() {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].position += cars[i].speed;

        // Wrap around at the end of the road
        if (cars[i].position >= ROAD_LENGTH) {
            cars[i].position = 0;
        }

        // Slow down if there is a car in front of us
        for (int j = i + 1; j < NUM_CARS; j++) {
            if (cars[j].position < cars[i].position) {
                cars[i].speed = cars[j].speed;
            }
        }
    }
}

void draw_road() {
    for (int i = 0; i < ROAD_LENGTH; i++) {
        printf(".");
    }
    printf("\n");

    for (int i = 0; i < NUM_CARS; i++) {
        printf("C");
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    initialize_cars();

    while (1) {
        update_cars();
        draw_road();
    }

    return 0;
}