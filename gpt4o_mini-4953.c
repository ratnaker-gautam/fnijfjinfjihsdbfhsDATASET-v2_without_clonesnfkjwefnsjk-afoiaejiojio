//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_POS 10

typedef struct {
    int x;
    int y;
} Robot;

// Function to initialize the robot's position
void initRobot(Robot* robot) {
    robot->x = 0;
    robot->y = 0;
}

// Function to print the current position of the robot
void printPosition(Robot* robot) {
    printf("Robot is at position (%d, %d)\n", robot->x, robot->y);
}

// Function to move the robot in a certain direction
// 0 = up, 1 = right, 2 = down, 3 = left
void moveRobot(Robot* robot, int direction) {
    switch (direction) {
        case 0:  // Move Up
            if (robot->y < MAX_POS) {
                robot->y++;
            } else {
                printf("Cannot move up! Maximum y position reached.\n");
            }
            break;
        case 1:  // Move Right
            if (robot->x < MAX_POS) {
                robot->x++;
            } else {
                printf("Cannot move right! Maximum x position reached.\n");
            }
            break;
        case 2:  // Move Down
            if (robot->y > -MAX_POS) {
                robot->y--;
            } else {
                printf("Cannot move down! Minimum y position reached.\n");
            }
            break;
        case 3:  // Move Left
            if (robot->x > -MAX_POS) {
                robot->x--;
            } else {
                printf("Cannot move left! Minimum x position reached.\n");
            }
            break;
        default:
            printf("Invalid direction!\n");
            break;
    }
}

// Function to randomize movement
void randomMovement(Robot* robot) {
    int direction = rand() % 4; // Random direction between 0 and 3
    moveRobot(robot, direction);
    printPosition(robot);
}

// Function to demonstrate a series of movements
void demonstrateMovements(Robot* robot) {
    for (int i = 0; i < 20; i++) {
        printf("Movement %d: ", i + 1);
        randomMovement(robot);
        usleep(500000); // Sleep for 0.5 seconds
    }
}

// Main function
int main() {
    Robot myRobot;

    // Initialize random seed
    srand(time(NULL));

    // Initialize robot
    initRobot(&myRobot);
    printPosition(&myRobot);

    // Demonstrate random movements
    demonstrateMovements(&myRobot);

    printf("Final Position: ");
    printPosition(&myRobot);

    return 0;
}