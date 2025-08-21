//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROAD_WIDTH 10
#define ROAD_LENGTH 100
#define NUM_VEHICLES 50

typedef struct vehicle {
    int x, y;
    int speed;
} vehicle;

int main() {
    srand(time(NULL));

    // Create the road
    char road[ROAD_WIDTH][ROAD_LENGTH];
    for (int i = 0; i < ROAD_WIDTH; i++) {
        for (int j = 0; j < ROAD_LENGTH; j++) {
            road[i][j] = ' ';
        }
    }

    // Create the vehicles
    vehicle vehicles[NUM_VEHICLES];
    for (int i = 0; i < NUM_VEHICLES; i++) {
        vehicles[i].x = rand() % ROAD_WIDTH;
        vehicles[i].y = rand() % ROAD_LENGTH;
        vehicles[i].speed = rand() % 5 + 1;
    }

    // Simulate traffic
    while (1) {
        // Update the positions of the vehicles
        for (int i = 0; i < NUM_VEHICLES; i++) {
            vehicles[i].y += vehicles[i].speed;

            // Check if the vehicle has reached the end of the road
            if (vehicles[i].y >= ROAD_LENGTH) {
                vehicles[i].y = 0;
            }
        }

        // Clear the road
        for (int i = 0; i < ROAD_WIDTH; i++) {
            for (int j = 0; j < ROAD_LENGTH; j++) {
                road[i][j] = ' ';
            }
        }

        // Draw the vehicles
        for (int i = 0; i < NUM_VEHICLES; i++) {
            road[vehicles[i].x][vehicles[i].y] = '#';
        }

        // Print the road
        for (int i = 0; i < ROAD_WIDTH; i++) {
            for (int j = 0; j < ROAD_LENGTH; j++) {
                printf("%c", road[i][j]);
            }
            printf("\n");
        }

        // Sleep for a short period of time
        usleep(100000);
    }

    return 0;
}