//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the robot's state
typedef struct {
    int x;
    int y;
    int direction; // 0 for up, 1 for right, 2 for down, 3 for left
} RobotState;

// Initialize the robot's state
RobotState robotState = {0, 0, 0};

// Define the robot's movement functions
void moveForward(RobotState *robotState) {
    switch (robotState->direction) {
        case 0:
            robotState->y++;
            break;
        case 1:
            robotState->x++;
            break;
        case 2:
            robotState->y--;
            break;
        case 3:
            robotState->x--;
            break;
    }
}

void turnLeft(RobotState *robotState) {
    robotState->direction = (robotState->direction + 1) % 4;
}

void turnRight(RobotState *robotState) {
    robotState->direction = (robotState->direction - 1 + 4) % 4;
}

// Define the main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Loop forever
    while (1) {
        // Get a random number between 0 and 3
        int randomNumber = rand() % 4;

        // Perform the corresponding action
        switch (randomNumber) {
            case 0:
                moveForward(&robotState);
                break;
            case 1:
                turnLeft(&robotState);
                break;
            case 2:
                turnRight(&robotState);
                break;
            case 3:
                // Do nothing
                break;
        }

        // Print the robot's state
        printf("Robot state: (%d, %d, %d)\n", robotState.x, robotState.y, robotState.direction);
    }

    return 0;
}