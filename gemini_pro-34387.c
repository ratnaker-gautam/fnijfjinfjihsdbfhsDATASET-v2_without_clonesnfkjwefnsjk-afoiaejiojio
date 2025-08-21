//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: systematic
#include <stdio.h>
#include <stdlib.h>

#define UP 1
#define DOWN 2
#define LEFT 3
#define RIGHT 4

int main() {
    int direction = UP;
    int x = 0;
    int y = 0;

    while (1) {
        switch (direction) {
            case UP:
                y++;
                break;
            case DOWN:
                y--;
                break;
            case LEFT:
                x--;
                break;
            case RIGHT:
                x++;
                break;
        }

        // Check if the robot has reached the edge of the table
        if (x < 0 || x >= 5 || y < 0 || y >= 5) {
            // Turn the robot around
            switch (direction) {
                case UP:
                    direction = DOWN;
                    break;
                case DOWN:
                    direction = UP;
                    break;
                case LEFT:
                    direction = RIGHT;
                    break;
                case RIGHT:
                    direction = LEFT;
                    break;
            }
        }

        // Print the robot's current position
        printf("Robot's current position: (%d, %d)\n", x, y);
    }

    return 0;
}