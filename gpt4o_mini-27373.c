//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define GRID_SIZE 10

typedef struct {
    int x;
    int y;
} Robot;

void initialize(Robot *robot) {
    robot->x = GRID_SIZE / 2;
    robot->y = GRID_SIZE / 2;
}

void printPosition(Robot robot) {
    printf("Robot is at position (%d, %d)\n\n", robot.x, robot.y);
}

void moveUp(Robot *robot) {
    if (robot->y < GRID_SIZE - 1) {
        robot->y++;
    } else {
        printf("Can't move up, reached the top limit!\n");
    }
}

void moveDown(Robot *robot) {
    if (robot->y > 0) {
        robot->y--;
    } else {
        printf("Can't move down, reached the bottom limit!\n");
    }
}

void moveLeft(Robot *robot) {
    if (robot->x > 0) {
        robot->x--;
    } else {
        printf("Can't move left, reached the left limit!\n");
    }
}

void moveRight(Robot *robot) {
    if (robot->x < GRID_SIZE - 1) {
        robot->x++;
    } else {
        printf("Can't move right, reached the right limit!\n");
    }
}

void printHelp() {
    printf("Commands:\n");
    printf("w - Move Up\n");
    printf("s - Move Down\n");
    printf("a - Move Left\n");
    printf("d - Move Right\n");
    printf("q - Quit\n");
    printf("h - Help\n");
}

int main() {
    Robot robot;
    char command;

    initialize(&robot);
    printPosition(robot);
    printHelp();

    while (1) {
        printf("Enter command: ");
        command = getchar();
        getchar(); // Clear the newline character

        switch (command) {
            case 'w':
                moveUp(&robot);
                break;
            case 's':
                moveDown(&robot);
                break;
            case 'a':
                moveLeft(&robot);
                break;
            case 'd':
                moveRight(&robot);
                break;
            case 'q':
                printf("Exiting...\n");
                exit(0);
            case 'h':
                printHelp();
                break;
            default:
                printf("Unknown command! Please try again.\n");
                continue;
        }
        printPosition(robot);
    }

    return 0;
}