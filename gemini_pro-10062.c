//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

// Robot movement control
int main() {
    // Initialize random seed
    srand(time(NULL));

    // Define robot position and orientation
    int x = 0, y = 0, orientation = 0;

    // Define movement commands
    char commands[] = "FLFRFLFRFLF";

    // Execute movement commands
    for (int i = 0; i < strlen(commands); i++) {
        switch (commands[i]) {
            case 'F':
                // Move forward
                switch (orientation) {
                    case 0:
                        y++;
                        break;
                    case 1:
                        x++;
                        break;
                    case 2:
                        y--;
                        break;
                    case 3:
                        x--;
                        break;
                }
                break;
            case 'L':
                // Turn left
                orientation = (orientation + 1) % 4;
                break;
            case 'R':
                // Turn right
                orientation = (orientation + 3) % 4;
                break;
        }

        // Print robot position and orientation
        printf("Position: (%d, %d)\n", x, y);
        printf("Orientation: %d\n", orientation);

        // Sleep for 1 second
        sleep(1);
    }

    // Print final robot position and orientation
    printf("Final position: (%d, %d)\n", x, y);
    printf("Final orientation: %d\n", orientation);

    return 0;
}