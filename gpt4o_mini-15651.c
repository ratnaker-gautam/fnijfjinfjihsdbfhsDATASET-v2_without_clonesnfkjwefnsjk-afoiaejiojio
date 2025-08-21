//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 100

typedef struct {
    int x;
    int y;
    char direction; // 'N', 'E', 'S', 'W'
} Robot;

// Function to initialize the robot's starting position and direction
void initializeRobot(Robot *robot) {
    robot->x = 0; // starting x coordinate
    robot->y = 0; // starting y coordinate
    robot->direction = 'N'; // facing North
}

// Function to print the robot's current position and direction
void printStatus(const Robot *robot) {
    printf("Robot Position: (%d, %d), Direction: %c\n", robot->x, robot->y, robot->direction);
}

// Function to move the robot forward
void moveForward(Robot *robot) {
    switch (robot->direction) {
        case 'N':
            robot->y += 1;
            break;
        case 'E':
            robot->x += 1;
            break;
        case 'S':
            robot->y -= 1;
            break;
        case 'W':
            robot->x -= 1;
            break;
    }
    printStatus(robot);
}

// Function to move the robot backward
void moveBackward(Robot *robot) {
    switch (robot->direction) {
        case 'N':
            robot->y -= 1;
            break;
        case 'E':
            robot->x -= 1;
            break;
        case 'S':
            robot->y += 1;
            break;
        case 'W':
            robot->x += 1;
            break;
    }
    printStatus(robot);
}

// Function to turn the robot left
void turnLeft(Robot *robot) {
    switch (robot->direction) {
        case 'N':
            robot->direction = 'W';
            break;
        case 'E':
            robot->direction = 'N';
            break;
        case 'S':
            robot->direction = 'E';
            break;
        case 'W':
            robot->direction = 'S';
            break;
    }
    printStatus(robot);
}

// Function to turn the robot right
void turnRight(Robot *robot) {
    switch (robot->direction) {
        case 'N':
            robot->direction = 'E';
            break;
        case 'E':
            robot->direction = 'S';
            break;
        case 'S':
            robot->direction = 'W';
            break;
        case 'W':
            robot->direction = 'N';
            break;
    }
    printStatus(robot);
}

// Function to execute commands
void executeCommand(Robot *robot, const char *command) {
    if (strcmp(command, "MOVE FORWARD") == 0) {
        moveForward(robot);
    } else if (strcmp(command, "MOVE BACKWARD") == 0) {
        moveBackward(robot);
    } else if (strcmp(command, "TURN LEFT") == 0) {
        turnLeft(robot);
    } else if (strcmp(command, "TURN RIGHT") == 0) {
        turnRight(robot);
    } else {
        printf("Unknown command: %s\n", command);
    }
}

int main() {
    Robot robot;
    char command[MAX_COMMAND_LENGTH];

    initializeRobot(&robot);
    printStatus(&robot);

    while (1) {
        printf("Enter a command (or type 'EXIT' to quit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline

        if (strcmp(command, "EXIT") == 0) {
            break;
        }

        executeCommand(&robot, command);
    }

    return 0;
}