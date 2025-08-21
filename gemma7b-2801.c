//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>

// Define the RC vehicle structure
typedef struct rc_vehicle {
    int x;
    int y;
    int direction;
} rc_vehicle;

// Create a global variable to store the RC vehicle
rc_vehicle vehicle;

void move_vehicle() {
    switch (vehicle.direction) {
        case 0:
            vehicle.x++;
            break;
        case 1:
            vehicle.y++;
            break;
        case 2:
            vehicle.x--;
            break;
        case 3:
            vehicle.y--;
            break;
    }
}

int main() {
    // Initialize the RC vehicle
    vehicle.x = 0;
    vehicle.y = 0;
    vehicle.direction = 0;

    // Enter the main loop
    while (1) {
        // Get the user input
        int input = getchar();

        // Check if the user has entered a command
        if (input == 'w') {
            vehicle.direction = 0;
            move_vehicle();
        } else if (input == 'a') {
            vehicle.direction = 2;
            move_vehicle();
        } else if (input == 's') {
            vehicle.direction = 3;
            move_vehicle();
        } else if (input == 'd') {
            vehicle.direction = 1;
            move_vehicle();
        } else if (input == 'q') {
            exit(0);
        }
    }

    return 0;
}