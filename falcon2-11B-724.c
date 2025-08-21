//Falcon2-11B DATASET v1.0 Category: Haunted House Simulator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int door_index = 0; // Index of the door that is currently open
    int ghost_index = 0; // Index of the ghost that is currently active
    int escape_count = 0; // Number of times the user has escaped from the ghost

    // Create an array of doors
    int doors[10] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

    // Create an array of ghosts
    int ghosts[10] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

    // Set the initial state of the doors and ghosts
    for (int i = 0; i < 10; i++) {
        doors[i] = rand() % 2; // 0 means closed, 1 means open
        ghosts[i] = rand() % 2; // 0 means not active, 1 means active
    }

    // Print the initial state of the doors and ghosts
    printf("Initial state of doors:\n");
    for (int i = 0; i < 10; i++) {
        if (doors[i]) {
            printf("Door %d is open.\n", i+1);
        } else {
            printf("Door %d is closed.\n", i+1);
        }
    }

    printf("Initial state of ghosts:\n");
    for (int i = 0; i < 10; i++) {
        if (ghosts[i]) {
            printf("Ghost %d is active.\n", i+1);
        } else {
            printf("Ghost %d is not active.\n", i+1);
        }
    }

    // Start the simulation loop
    while (escape_count < 10) {
        // Select a random door to open
        if (rand() % 2) {
            door_index = rand() % 10;
        } else {
            door_index = rand() % 10;
        }

        // Select a random ghost to appear
        if (rand() % 2) {
            ghost_index = rand() % 10;
        } else {
            ghost_index = rand() % 10;
        }

        // Check if the user can escape from the ghost
        if (ghosts[ghost_index]) {
            if (doors[door_index]) {
                printf("Ghost %d appears! You can escape from the ghost by going through the open door %d.\n", ghost_index+1, door_index+1);
                escape_count++;
            } else {
                printf("Ghost %d appears! You cannot escape from the ghost because the door %d is closed.\n", ghost_index+1, door_index+1);
            }
        } else {
            printf("Ghost %d appears! You cannot escape from the ghost because the ghost is not active.\n", ghost_index+1);
        }

        // Update the state of the doors and ghosts
        doors[door_index] =!doors[door_index]; // Close or open the door based on its current state
        ghosts[ghost_index] = rand() % 2; // Activate or deactivate the ghost based on a random number
    }

    // Print the final state of the doors and ghosts
    printf("Final state of doors:\n");
    for (int i = 0; i < 10; i++) {
        if (doors[i]) {
            printf("Door %d is open.\n", i+1);
        } else {
            printf("Door %d is closed.\n", i+1);
        }
    }

    printf("Final state of ghosts:\n");
    for (int i = 0; i < 10; i++) {
        if (ghosts[i]) {
            printf("Ghost %d is active.\n", i+1);
        } else {
            printf("Ghost %d is not active.\n", i+1);
        }
    }

    return 0;
}