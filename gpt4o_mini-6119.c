//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_COMMAND_LENGTH 100

// Robot status structure
typedef struct {
    int x;
    int y;
    char direction; // 'N', 'E', 'S', 'W' for North, East, South, West
} Robot;

// Function to initialize the robot
void initRobot(Robot *robot) {
    robot->x = 0;
    robot->y = 0;
    robot->direction = 'N';
}

// Function to print the robot's current position and direction
void printStatus(Robot *robot) {
    printf("Robot is at (%d, %d) facing %c\n", robot->x, robot->y, robot->direction);
}

// Function to move the robot forward
void moveForward(Robot *robot) {
    switch (robot->direction) {
        case 'N': robot->y += 1; break;
        case 'E': robot->x += 1; break;
        case 'S': robot->y -= 1; break;
        case 'W': robot->x -= 1; break;
    }
    printStatus(robot);
}

// Function to turn the robot left
void turnLeft(Robot *robot) {
    switch (robot->direction) {
        case 'N': robot->direction = 'W'; break;
        case 'E': robot->direction = 'N'; break;
        case 'S': robot->direction = 'E'; break;
        case 'W': robot->direction = 'S'; break;
    }
    printf("Turned Left, now facing %c\n", robot->direction);
}

// Function to turn the robot right
void turnRight(Robot *robot) {
    switch (robot->direction) {
        case 'N': robot->direction = 'E'; break;
        case 'E': robot->direction = 'S'; break;
        case 'S': robot->direction = 'W'; break;
        case 'W': robot->direction = 'N'; break;
    }
    printf("Turned Right, now facing %c\n", robot->direction);
}

// Function to handle user commands
void handleCommand(Robot *robot, char *command) {
    if (strcmp(command, "MOVE") == 0) {
        moveForward(robot);
    } else if (strcmp(command, "LEFT") == 0) {
        turnLeft(robot);
    } else if (strcmp(command, "RIGHT") == 0) {
        turnRight(robot);
    } else if (strcmp(command, "STATUS") == 0) {
        printStatus(robot);
    } else if (strcmp(command, "EXIT") == 0) {
        printf("Exiting the robot control program.\n");
        exit(0);
    } else {
        printf("Unknown command: %s\n", command);
    }
}

// Main function
int main() {
    Robot myRobot;
    char command[MAX_COMMAND_LENGTH];

    initRobot(&myRobot);
    printf("Robot Control System Started.\n");

    while (1) {
        printf("Enter command (MOVE, LEFT, RIGHT, STATUS, EXIT): ");
        if (fgets(command, sizeof(command), stdin) != NULL) {
            // Remove trailing newline character
            command[strcspn(command, "\n")] = 0;
            handleCommand(&myRobot, command);
        } else {
            printf("Error reading command.\n");
        }
        usleep(100000); // Small delay for better readability
    }

    return 0;
}