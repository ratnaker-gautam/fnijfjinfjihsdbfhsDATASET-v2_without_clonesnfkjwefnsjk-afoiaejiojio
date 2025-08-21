//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x;
    int y;
    int direction; // 0: north, 1: east, 2: south, 3: west
} Robot;

// Initialize the robot
void initRobot(Robot *robot) {
    // Set the robot's initial position
    robot->x = 0;
    robot->y = 0;
    
    // Set the robot's initial direction
    robot->direction = 0;
}

// Move the robot forward
void moveForward(Robot *robot) {
    // Get the robot's current direction
    int direction = robot->direction;
    
    // Move the robot forward one unit in the specified direction
    switch (direction) {
        case 0: // north
            robot->y++;
            break;
        case 1: // east
            robot->x++;
            break;
        case 2: // south
            robot->y--;
            break;
        case 3: // west
            robot->x--;
            break;
    }
}

// Turn the robot left
void turnLeft(Robot *robot) {
    // Get the robot's current direction
    int direction = robot->direction;
    
    // Turn the robot left one unit
    robot->direction = (direction + 3) % 4;
}

// Turn the robot right
void turnRight(Robot *robot) {
    // Get the robot's current direction
    int direction = robot->direction;
    
    // Turn the robot right one unit
    robot->direction = (direction + 1) % 4;
}

// Print the robot's current position and direction
void printRobot(Robot *robot) {
    // Get the robot's current position and direction
    int x = robot->x;
    int y = robot->y;
    int direction = robot->direction;
    
    // Print the robot's current position and direction
    printf("Robot is at (%d, %d) facing %d\n", x, y, direction);
}

// Main function
int main() {
    // Initialize the robot
    Robot robot;
    initRobot(&robot);
    
    // Print the robot's initial position and direction
    printRobot(&robot);
    
    // Move the robot forward
    moveForward(&robot);
    
    // Turn the robot left
    turnLeft(&robot);
    
    // Move the robot forward again
    moveForward(&robot);
    
    // Turn the robot right
    turnRight(&robot);
    
    // Print the robot's final position and direction
    printRobot(&robot);
    
    return 0;
}