//Gemma-7B DATASET v1.0 Category: Robot movement control ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

void main() {
    int x = 0, y = 0, direction = 0;
    char movement = ' ';

    while (1) {
        // Calculate next position based on direction and movement
        switch (direction) {
            case 0:
                x++;
                break;
            case 1:
                y++;
                break;
            case 2:
                x--;
                break;
            case 3:
                y--;
                break;
        }

        // Move C Robot
        printf("C Robot moves to (%d, %d)\n", x, y);

        // Get user input for next movement
        movement = getchar();

        // Update direction based on user input
        switch (movement) {
            case 'f':
                direction = 0;
                break;
            case 'b':
                direction = 2;
                break;
            case 'r':
                direction = 1;
                break;
            case 'l':
                direction = 3;
                break;
        }

        // Pause for visual effect
        sleep(1);
    }
}