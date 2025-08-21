//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define MAX_CARS 100

struct car {
    int x, y;
    int speed;
    int direction;
};

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create an array of cars
    struct car cars[MAX_CARS];

    // Initialize the cars
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].x = rand() % 100;
        cars[i].y = rand() % 100;
        cars[i].speed = rand() % 10;
        cars[i].direction = rand() % 4;
    }

    // Run the simulation
    while (1) {
        // Update the cars' positions
        for (int i = 0; i < MAX_CARS; i++) {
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

            // Wrap the cars around the edges of the screen
            if (cars[i].x < 0) cars[i].x = 100;
            if (cars[i].x > 100) cars[i].x = 0;
            if (cars[i].y < 0) cars[i].y = 100;
            if (cars[i].y > 100) cars[i].y = 0;

            // Check for collisions
            for (int j = i + 1; j < MAX_CARS; j++) {
                if (cars[i].x == cars[j].x && cars[i].y == cars[j].y) {
                    // The cars have collided!
                    cars[i].speed = 0;
                    cars[j].speed = 0;
                }
            }
        }

        // Draw the cars
        for (int i = 0; i < MAX_CARS; i++) {
            printf(".");
        }
        printf("\n");
    }

    return 0;
}