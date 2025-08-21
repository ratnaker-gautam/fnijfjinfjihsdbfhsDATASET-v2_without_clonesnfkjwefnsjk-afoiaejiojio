//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define NUM_INTERSECTIONS 4
#define NUM_CARS 100
#define MAX_SPEED 10
#define MIN_SPEED 1
#define ROAD_LENGTH 100

// Data structures
typedef struct {
    int x;
    int y;
    int speed;
    int direction; // 0: north, 1: east, 2: south, 3: west
} Car;

typedef struct {
    int x;
    int y;
    int num_cars;
} Intersection;

// Global variables
Car cars[NUM_CARS];
Intersection intersections[NUM_INTERSECTIONS];

// Functions
void initialize();
void update();
void draw();

// Main function
int main() {
    initialize();

    while (1) {
        update();
        draw();
    }

    return 0;
}

// Initializes the simulation
void initialize() {
    // Initialize intersections
    for (int i = 0; i < NUM_INTERSECTIONS; i++) {
        intersections[i].x = i * ROAD_LENGTH;
        intersections[i].y = i * ROAD_LENGTH;
        intersections[i].num_cars = 0;
    }

    // Initialize cars
    srand(time(NULL));
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].x = rand() % ROAD_LENGTH;
        cars[i].y = rand() % ROAD_LENGTH;
        cars[i].speed = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
        cars[i].direction = rand() % 4;
    }
}

// Updates the simulation
void update() {
    // Move cars
    for (int i = 0; i < NUM_CARS; i++) {
        switch (cars[i].direction) {
            case 0: // North
                cars[i].y -= cars[i].speed;
                break;
            case 1: // East
                cars[i].x += cars[i].speed;
                break;
            case 2: // South
                cars[i].y += cars[i].speed;
                break;
            case 3: // West
                cars[i].x -= cars[i].speed;
                break;
        }

        // Check for collisions
        for (int j = i + 1; j < NUM_CARS; j++) {
            if (cars[i].x == cars[j].x && cars[i].y == cars[j].y) {
                cars[i].speed = 0;
                cars[j].speed = 0;
            }
        }

        // Check for intersections
        for (int k = 0; k < NUM_INTERSECTIONS; k++) {
            if (cars[i].x == intersections[k].x && cars[i].y == intersections[k].y) {
                cars[i].speed = 0;
                intersections[k].num_cars++;
            }
        }
    }
}

// Draws the simulation
void draw() {
    // Clear the screen
    printf("\033[2J\033[1;1H");

    // Draw the roads
    for (int i = 0; i < ROAD_LENGTH; i++) {
        for (int j = 0; j < ROAD_LENGTH; j++) {
            printf("-");
        }
        printf("\n");
    }

    // Draw the intersections
    for (int i = 0; i < NUM_INTERSECTIONS; i++) {
        printf("+");
    }
    printf("\n");

    // Draw the cars
    for (int i = 0; i < NUM_CARS; i++) {
        printf("C");
    }
}