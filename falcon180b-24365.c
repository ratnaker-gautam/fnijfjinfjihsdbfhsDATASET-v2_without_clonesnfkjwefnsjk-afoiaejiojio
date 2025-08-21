//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    char *vehicle = "Remote Control Vehicle";
    printf("Welcome to the Remote Control Vehicle Simulation!\n");
    printf("You are now in control of %s.\n", vehicle);
    printf("Press any key to start driving...\n");
    getchar();

    // Initialize random seed
    srand(time(NULL));

    // Define possible directions
    char *directions[] = {"forward", "backward", "left", "right"};

    // Main simulation loop
    while (1) {
        // Print current status
        printf("Current status: %s\n", vehicle);

        // Generate random direction
        int direction_index = rand() % 4;
        char *direction = directions[direction_index];

        // Move vehicle
        if (strcmp(direction, "forward") == 0) {
            printf("Moving forward...\n");
        } else if (strcmp(direction, "backward") == 0) {
            printf("Moving backward...\n");
        } else if (strcmp(direction, "left") == 0) {
            printf("Turning left...\n");
        } else if (strcmp(direction, "right") == 0) {
            printf("Turning right...\n");
        }

        // Check for collision
        if (rand() % 2 == 0) {
            printf("Collision detected! Game over.\n");
            break;
        }

        // Wait for user input
        printf("Press any key to continue...\n");
        getchar();
    }

    return 0;
}