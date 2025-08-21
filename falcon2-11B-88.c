//Falcon2-11B DATASET v1.0 Category: Robot movement control ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>

int main() {
    // Define the movements and directions
    const char* movements[] = {
        "FORWARD",
        "BACKWARD",
        "LEFT",
        "RIGHT",
        "STOP"
    };

    // Initialize the robot's position and direction
    int x = 0;
    int y = 0;
    int direction = 0;

    // Read user input
    char command[100];
    printf("Enter a command: ");
    fgets(command, sizeof(command), stdin);

    // Convert the user input to a movement
    for (int i = 0; i < sizeof(movements)/sizeof(movements[0]); i++) {
        if (strcmp(command, movements[i]) == 0) {
            direction = i;
            break;
        }
    }

    // Execute the movement
    switch (direction) {
        case 0: // Forward
            x += 1;
            break;
        case 1: // Backward
            x -= 1;
            break;
        case 2: // Left
            y -= 1;
            break;
        case 3: // Right
            y += 1;
            break;
        case 4: // Stop
            break;
    }

    // Print the robot's position
    printf("The robot is at (%d, %d)\n", x, y);

    return 0;
}