//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define GRID_SIZE 5
#define COMMAND_SIZE 20

typedef struct {
    int x;
    int y;
} Robot;

void initializeRobot(Robot *robot) {
    robot->x = 0;
    robot->y = 0;
}

void printGrid(Robot *robot) {
    printf("\nCurrent Robot Position: (%d, %d)\n", robot->x, robot->y);
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (i == robot->y && j == robot->x) {
                printf("[R] ");
            } else {
                printf("[ ] ");
            }
        }
        printf("\n");
    }
}

void moveRobot(Robot *robot, const char *direction) {
    if (strcmp(direction, "up") == 0) {
        if (robot->y > 0) robot->y--;
    } else if (strcmp(direction, "down") == 0) {
        if (robot->y < GRID_SIZE - 1) robot->y++;
    } else if (strcmp(direction, "left") == 0) {
        if (robot->x > 0) robot->x--;
    } else if (strcmp(direction, "right") == 0) {
        if (robot->x < GRID_SIZE - 1) robot->x++;
    } else {
        printf("Invalid command! Use 'up', 'down', 'left' or 'right'.\n");
    }
}

int main() {
    Robot robot;
    initializeRobot(&robot);

    char command[COMMAND_SIZE];

    printf("Welcome to the Robot Movement Simulator!\n");
    printf("You can control the robot using 'up', 'down', 'left', 'right'. Type 'exit' to quit.\n");
    printGrid(&robot);

    while (1) {
        printf("Enter command: ");
        fgets(command, COMMAND_SIZE, stdin);
        command[strcspn(command, "\n")] = 0; // Remove trailing newline

        if (strcmp(command, "exit") == 0) {
            break;
        }

        moveRobot(&robot, command);
        printGrid(&robot);
    }

    printf("Exiting the Robot Movement Simulator. Goodbye!\n");
    return 0;
}