//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_COMMAND_LENGTH 20

typedef struct {
    int x;
    int y;
    char direction[10];
} Robot;

void initializeRobot(Robot *robot) {
    robot->x = 0;
    robot->y = 0;
    strcpy(robot->direction, "north");
}

void moveForward(Robot *robot) {
    if (strcmp(robot->direction, "north") == 0) {
        robot->y += 1;
    } else if (strcmp(robot->direction, "south") == 0) {
        robot->y -= 1;
    } else if (strcmp(robot->direction, "east") == 0) {
        robot->x += 1;
    } else if (strcmp(robot->direction, "west") == 0) {
        robot->x -= 1;
    }
    printf("Robot moved forward. New position: (%d, %d)\n", robot->x, robot->y);
}

void moveBackward(Robot *robot) {
    if (strcmp(robot->direction, "north") == 0) {
        robot->y -= 1;
    } else if (strcmp(robot->direction, "south") == 0) {
        robot->y += 1;
    } else if (strcmp(robot->direction, "east") == 0) {
        robot->x -= 1;
    } else if (strcmp(robot->direction, "west") == 0) {
        robot->x += 1;
    }
    printf("Robot moved backward. New position: (%d, %d)\n", robot->x, robot->y);
}

void turnLeft(Robot *robot) {
    if (strcmp(robot->direction, "north") == 0) {
        strcpy(robot->direction, "west");
    } else if (strcmp(robot->direction, "west") == 0) {
        strcpy(robot->direction, "south");
    } else if (strcmp(robot->direction, "south") == 0) {
        strcpy(robot->direction, "east");
    } else if (strcmp(robot->direction, "east") == 0) {
        strcpy(robot->direction, "north");
    }
    printf("Robot turned left. New direction: %s\n", robot->direction);
}

void turnRight(Robot *robot) {
    if (strcmp(robot->direction, "north") == 0) {
        strcpy(robot->direction, "east");
    } else if (strcmp(robot->direction, "east") == 0) {
        strcpy(robot->direction, "south");
    } else if (strcmp(robot->direction, "south") == 0) {
        strcpy(robot->direction, "west");
    } else if (strcmp(robot->direction, "west") == 0) {
        strcpy(robot->direction, "north");
    }
    printf("Robot turned right. New direction: %s\n", robot->direction);
}

void displayPosition(Robot *robot) {
    printf("Current position: (%d, %d) facing %s\n", robot->x, robot->y, robot->direction);
}

int main() {
    Robot myRobot;
    char command[MAX_COMMAND_LENGTH];

    initializeRobot(&myRobot);
    printf("Robot initialized. Current position: (%d, %d) facing %s\n", myRobot.x, myRobot.y, myRobot.direction);

    while (1) {
        printf("Enter command (forward, backward, left, right, exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "forward") == 0) {
            moveForward(&myRobot);
        } else if (strcmp(command, "backward") == 0) {
            moveBackward(&myRobot);
        } else if (strcmp(command, "left") == 0) {
            turnLeft(&myRobot);
        } else if (strcmp(command, "right") == 0) {
            turnRight(&myRobot);
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting program.\n");
            break;
        } else {
            printf("Invalid command. Please try again.\n");
        }

        displayPosition(&myRobot);
    }

    return 0;
}