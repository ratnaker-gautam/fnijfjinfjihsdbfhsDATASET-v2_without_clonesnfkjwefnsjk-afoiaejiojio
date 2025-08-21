//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define GRID_SIZE 10

typedef struct {
    int x;
    int y;
} Robot;

void initializeRobot(Robot *robot) {
    robot->x = GRID_SIZE / 2; // Start in the middle of the grid
    robot->y = GRID_SIZE / 2;
}

void printPosition(const Robot *robot) {
    printf("Robot is at position (%d, %d)\n", robot->x, robot->y);
}

void moveRobot(Robot *robot, const char *command) {
    if (strcmp(command, "UP") == 0) {
        if (robot->y < GRID_SIZE - 1) robot->y++;
        else printf("Cannot move UP, out of grid bounds!\n");
    } 
    else if (strcmp(command, "DOWN") == 0) {
        if (robot->y > 0) robot->y--;
        else printf("Cannot move DOWN, out of grid bounds!\n");
    } 
    else if (strcmp(command, "LEFT") == 0) {
        if (robot->x > 0) robot->x--;
        else printf("Cannot move LEFT, out of grid bounds!\n");
    } 
    else if (strcmp(command, "RIGHT") == 0) {
        if (robot->x < GRID_SIZE - 1) robot->x++;
        else printf("Cannot move RIGHT, out of grid bounds!\n");
    } 
    else {
        printf("Invalid command!\n");
    }
}

void printGrid(const Robot *robot) {
    for (int y = GRID_SIZE - 1; y >= 0; y--) {
        for (int x = 0; x < GRID_SIZE; x++) {
            if (robot->x == x && robot->y == y) {
                printf("[R] ");
            } else {
                printf("[ ] ");
            }
        }
        printf("\n");
    }
    printf("\n");
}

void displayMenu() {
    printf("Enter commands to control the robot:\n");
    printf("'UP' to move up\n");
    printf("'DOWN' to move down\n");
    printf("'LEFT' to move left\n");
    printf("'RIGHT' to move right\n");
    printf("'QUIT' to exit the program\n");
}

int main() {
    Robot robot;
    char command[10];

    initializeRobot(&robot);
    displayMenu();

    while (1) {
        printPosition(&robot);
        printGrid(&robot);
        printf("Enter command: ");
        scanf("%s", command);

        if (strcmp(command, "QUIT") == 0) {
            printf("Exiting program...\n");
            break;
        }

        moveRobot(&robot, command);
    }

    return 0;
}