//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>

#define ROAD_WIDTH 5
#define ROAD_LENGTH 20
#define NUM_CARS 10

typedef struct {
    int x;
    int y;
} Car;

Car cars[NUM_CARS];

void init_cars() {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].x = i * ROAD_WIDTH;
        cars[i].y = 0;
    }
}

void move_cars() {
    for (int i = 0; i < NUM_CARS; i++) {
        // Move each car forward by one unit
        cars[i].y++;

        // Check if the car has reached the end of the road
        if (cars[i].y >= ROAD_LENGTH) {
            // Move the car back to the start of the road
            cars[i].y = 0;
        }
    }
}

void draw_road() {
    // Draw the road
    for (int i = 0; i < ROAD_LENGTH; i++) {
        for (int j = 0; j < ROAD_WIDTH; j++) {
            printf("*");
        }
        printf("\n");
    }
}

void draw_cars() {
    // Draw the cars
    for (int i = 0; i < NUM_CARS; i++) {
        printf("C");
    }
    printf("\n");
}

int main() {
    // Initialize the cars
    init_cars();

    // Draw the road
    draw_road();

    // Draw the cars
    draw_cars();

    // Move the cars
    move_cars();

    // Draw the road
    draw_road();

    // Draw the cars
    draw_cars();

    return 0;
}