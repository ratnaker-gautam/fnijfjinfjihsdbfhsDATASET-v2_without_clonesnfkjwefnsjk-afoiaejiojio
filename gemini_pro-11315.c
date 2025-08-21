//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: retro
// Retro Traffic Flow Simulation

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// ASCII art for cars
char cars[][4] = {
    "[]",
    "[_]",
    "[=]",
    "[o]",
    "[<>]",
    "[<>]"
};

// Road layout
char road[80][25] = {
    "----------------------------------------",
    "|                                        |",
    "|                                        |",
    "|                                        |",
    "|                                        |",
    "|                                        |",
    "|                                        |",
    "|                                        |",
    "----------------------------------------"
};

// Car positions
int car_pos[10][2] = {
    {0, 0},
    {0, 1},
    {0, 2},
    {0, 3},
    {0, 4},
    {0, 5},
    {0, 6},
    {0, 7},
    {0, 8},
    {0, 9}
};

// Car speeds
int car_speed[10] = {
    1,
    2,
    3,
    4,
    5,
    6,
    7,
    8,
    9,
    10
};

// Main function
int main() {
    // Seed random number generator
    srand(time(NULL));

    // Main loop
    while (true) {
        // Clear the screen
        system("clear");

        // Draw the road
        for (int i = 0; i < 80; i++) {
            for (int j = 0; j < 25; j++) {
                printf("%c", road[i][j]);
            }
            printf("\n");
        }

        // Move the cars
        for (int i = 0; i < 10; i++) {
            // Calculate new position
            car_pos[i][0] += car_speed[i];

            // Wrap around if necessary
            if (car_pos[i][0] > 79) {
                car_pos[i][0] = 0;
            }

            // Draw the car
            road[car_pos[i][0]][car_pos[i][1]] = cars[i][0];
        }

        // Sleep for a bit to slow down the simulation
        usleep(100000);
    }

    return 0;
}