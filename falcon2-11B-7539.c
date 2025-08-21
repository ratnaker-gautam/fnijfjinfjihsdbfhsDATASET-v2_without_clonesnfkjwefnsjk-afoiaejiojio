//Falcon2-11B DATASET v1.0 Category: Physics simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    // Set the initial position of the particle
    int x = 0;
    int y = 0;

    // Set the maximum number of steps the particle can take
    int max_steps = 1000;

    // Set the step size of the particle
    int step_size = 1;

    // Seed the random number generator
    srand(time(NULL));

    // Move the particle for the specified number of steps
    for (int i = 0; i < max_steps; i++) {
        // Generate a random direction for the particle to move in
        int dir = rand() % 4; // 0 = up, 1 = right, 2 = down, 3 = left

        // Move the particle in the specified direction
        switch (dir) {
            case 0: // Up
                y -= step_size;
                break;
            case 1: // Right
                x += step_size;
                break;
            case 2: // Down
                y += step_size;
                break;
            case 3: // Left
                x -= step_size;
                break;
            default:
                break;
        }

        // Check if the particle has moved out of bounds
        if (x < 0 || x > 100 || y < 0 || y > 100) {
            break; // Stop the simulation
        }
    }

    // Print the final position of the particle
    printf("Final position: (%d, %d)\n", x, y);

    return 0;
}