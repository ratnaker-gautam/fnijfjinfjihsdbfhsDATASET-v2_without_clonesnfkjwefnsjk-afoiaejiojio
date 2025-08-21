//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#define ROBOT_LEFT 1
#define ROBOT_RIGHT 2
#define ROBOT_UP 3
#define ROBOT_DOWN 4
#define ROBOT_STOP 0

int main() {
    // Initialize the robot's position and orientation
    int x = 0;
    int y = 0;
    int orientation = ROBOT_RIGHT;

    // Create a loop to control the robot's movement
    while (1) {
        // Get the user's input
        char input = getchar();

        // Update the robot's position and orientation based on the user's input
        switch (input) {
            case 'w':
                if (orientation == ROBOT_RIGHT) {
                    x++;
                } else if (orientation == ROBOT_LEFT) {
                    x--;
                } else if (orientation == ROBOT_UP) {
                    y++;
                } else if (orientation == ROBOT_DOWN) {
                    y--;
                }
                break;
            case 's':
                if (orientation == ROBOT_RIGHT) {
                    x--;
                } else if (orientation == ROBOT_LEFT) {
                    x++;
                } else if (orientation == ROBOT_UP) {
                    y--;
                } else if (orientation == ROBOT_DOWN) {
                    y++;
                }
                break;
            case 'a':
                if (orientation == ROBOT_RIGHT) {
                    orientation = ROBOT_UP;
                } else if (orientation == ROBOT_LEFT) {
                    orientation = ROBOT_DOWN;
                } else if (orientation == ROBOT_UP) {
                    orientation = ROBOT_LEFT;
                } else if (orientation == ROBOT_DOWN) {
                    orientation = ROBOT_RIGHT;
                }
                break;
            case 'd':
                if (orientation == ROBOT_RIGHT) {
                    orientation = ROBOT_DOWN;
                } else if (orientation == ROBOT_LEFT) {
                    orientation = ROBOT_UP;
                } else if (orientation == ROBOT_UP) {
                    orientation = ROBOT_RIGHT;
                } else if (orientation == ROBOT_DOWN) {
                    orientation = ROBOT_LEFT;
                }
                break;
            case 'q':
                exit(0);
                break;
        }

        // Print the robot's position and orientation
        printf("Robot position: (%d, %d)\n", x, y);
        printf("Robot orientation: ");
        switch (orientation) {
            case ROBOT_LEFT:
                printf("LEFT\n");
                break;
            case ROBOT_RIGHT:
                printf("RIGHT\n");
                break;
            case ROBOT_UP:
                printf("UP\n");
                break;
            case ROBOT_DOWN:
                printf("DOWN\n");
                break;
        }
    }

    return 0;
}