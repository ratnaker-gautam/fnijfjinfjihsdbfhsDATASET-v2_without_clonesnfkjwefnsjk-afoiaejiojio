//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 100

typedef struct {
    int x;
    int y;
    char direction[10];
} Robot;

void initializeRobot(Robot *robot) {
    robot->x = 0;
    robot->y = 0;
    strcpy(robot->direction, "NORTH");  // Initial direction
    printf("Robot initialized at position (%d, %d) facing %s.\n", robot->x, robot->y, robot->direction);
}

void moveForward(Robot *robot) {
    if (strcmp(robot->direction, "NORTH") == 0) {
        robot->y += 1;
    } else if (strcmp(robot->direction, "SOUTH") == 0) {
        robot->y -= 1;
    } else if (strcmp(robot->direction, "EAST") == 0) {
        robot->x += 1;
    } else if (strcmp(robot->direction, "WEST") == 0) {
        robot->x -= 1;
    }
    printf("Moving forward to position (%d, %d).\n", robot->x, robot->y);
}

void turnLeft(Robot *robot) {
    if (strcmp(robot->direction, "NORTH") == 0) {
        strcpy(robot->direction, "WEST");
    } else if (strcmp(robot->direction, "WEST") == 0) {
        strcpy(robot->direction, "SOUTH");
    } else if (strcmp(robot->direction, "SOUTH") == 0) {
        strcpy(robot->direction, "EAST");
    } else if (strcmp(robot->direction, "EAST") == 0) {
        strcpy(robot->direction, "NORTH");
    }
    printf("Turning left. Now facing %s.\n", robot->direction);
}

void turnRight(Robot *robot) {
    if (strcmp(robot->direction, "NORTH") == 0) {
        strcpy(robot->direction, "EAST");
    } else if (strcmp(robot->direction, "EAST") == 0) {
        strcpy(robot->direction, "SOUTH");
    } else if (strcmp(robot->direction, "SOUTH") == 0) {
        strcpy(robot->direction, "WEST");
    } else if (strcmp(robot->direction, "WEST") == 0) {
        strcpy(robot->direction, "NORTH");
    }
    printf("Turning right. Now facing %s.\n", robot->direction);
}

void displayStatus(Robot *robot) {
    printf("Current position: (%d, %d) facing %s.\n", robot->x, robot->y, robot->direction);
}

int main() {
    Robot robot;
    char command[MAX_COMMAND_LENGTH];

    initializeRobot(&robot);

    while (1) {
        printf("Enter command (MOVE, LEFT, RIGHT, STATUS, EXIT): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0;  // Remove newline character

        if (strcmp(command, "MOVE") == 0) {
            moveForward(&robot);
        } else if (strcmp(command, "LEFT") == 0) {
            turnLeft(&robot);
        } else if (strcmp(command, "RIGHT") == 0) {
            turnRight(&robot);
        } else if (strcmp(command, "STATUS") == 0) {
            displayStatus(&robot);
        } else if (strcmp(command, "EXIT") == 0) {
            printf("Exiting the program.\n");
            break;
        } else {
            printf("Invalid command! Please try again.\n");
        }
    }

    return 0;
}