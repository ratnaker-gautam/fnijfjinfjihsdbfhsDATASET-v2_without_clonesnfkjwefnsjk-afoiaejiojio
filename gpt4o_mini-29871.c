//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: retro
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

#define GRID_SIZE 10

typedef struct {
    int x;
    int y;
} Robot;

void initializeRobot(Robot *robot) {
    robot->x = GRID_SIZE / 2;
    robot->y = GRID_SIZE / 2;
}

void printGrid(Robot *robot) {
    system("clear"); // Use 'clear' for Linux terminal
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (i == robot->y && j == robot->x) {
                printf(" R "); // R represents the robot
            } else {
                printf(" . "); // Dot represents empty space
            }
        }
        printf("\n");
    }
}

void moveRobot(Robot *robot, char direction) {
    switch (direction) {
        case 'w': // Move up
            if (robot->y > 0) robot->y--;
            break;
        case 's': // Move down
            if (robot->y < GRID_SIZE - 1) robot->y++;
            break;
        case 'a': // Move left
            if (robot->x > 0) robot->x--;
            break;
        case 'd': // Move right
            if (robot->x < GRID_SIZE - 1) robot->x++;
            break;
    }
}

int main() {
    Robot robot;
    initializeRobot(&robot);
    char command;

    printf("Welcome to Robot Movement Control!\n");
    printf("Control the robot with the following keys:\n");
    printf("W - Move Up\n");
    printf("S - Move Down\n");
    printf("A - Move Left\n");
    printf("D - Move Right\n");
    printf("Q - Quit the program\n");

    while (1) {
        printGrid(&robot);
        printf("Enter command: ");
        command = getchar();
        getchar(); // To consume the newline character

        if (command == 'q' || command == 'Q') {
            printf("Goodbye!\n");
            break;
        }
        moveRobot(&robot, command);
    }

    return 0;
}