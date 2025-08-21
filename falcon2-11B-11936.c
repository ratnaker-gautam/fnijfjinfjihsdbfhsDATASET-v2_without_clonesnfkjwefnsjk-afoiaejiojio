//Falcon2-11B DATASET v1.0 Category: Robot movement control ; Style: innovative
#include <stdio.h>

int main() {
    // Define robot coordinates
    int x = 0;
    int y = 0;

    // Define movement directions
    int forward = 1;
    int left = 2;
    int right = 3;

    // Define movement speed
    int speed = 1;

    // Initialize robot position
    x = 0;
    y = 0;

    // Main loop
    while (1) {
        // Prompt user for movement command
        printf("Enter movement command (forward, left, right): ");
        char command = getchar();

        // Process movement command
        switch (command) {
            case 'f': // Forward
                x += speed;
                break;
            case 'l': // Left
                y -= speed;
                break;
            case 'r': // Right
                y += speed;
                break;
            default:
                printf("Invalid command\n");
                break;
        }

        // Check for movement limit
        if (x < 0 || x > 10 || y < 0 || y > 10) {
            printf("Robot out of bounds\n");
            break;
        }

        // Print robot position
        printf("Robot position: (%d, %d)\n", x, y);

        // Delay for smooth movement
        sleep(1);
    }

    return 0;
}