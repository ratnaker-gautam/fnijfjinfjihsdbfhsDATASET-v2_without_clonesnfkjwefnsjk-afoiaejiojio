//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define ARENA_SIZE 10

typedef struct{
    int x;
    int y;
} Robot;

void initializeRobot(Robot *robot) {
    robot->x = 0;
    robot->y = 0;
    printf("Robot initialized at position (%d, %d).\n", robot->x, robot->y);
}

void displayArena(Robot *robot) {
    printf("\n--- Arena ---\n");
    for (int i = 0; i < ARENA_SIZE; i++) {
        for (int j = 0; j < ARENA_SIZE; j++) {
            if (robot->x == i && robot->y == j) {
                printf("R ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
    printf("-------------\n");
}

void moveRobot(Robot *robot, char direction) {
    switch (direction) {
        case 'w': // Move up
            if (robot->x > 0) {
                robot->x--;
                printf("Moved Up to position (%d, %d)\n", robot->x, robot->y);
            } else {
                printf("Can't move Up, out of bounds!\n");
            }
            break;
        case 's': // Move down
            if (robot->x < ARENA_SIZE - 1) {
                robot->x++;
                printf("Moved Down to position (%d, %d)\n", robot->x, robot->y);
            } else {
                printf("Can't move Down, out of bounds!\n");
            }
            break;
        case 'a': // Move left
            if (robot->y > 0) {
                robot->y--;
                printf("Moved Left to position (%d, %d)\n", robot->x, robot->y);
            } else {
                printf("Can't move Left, out of bounds!\n");
            }
            break;
        case 'd': // Move right
            if (robot->y < ARENA_SIZE - 1) {
                robot->y++;
                printf("Moved Right to position (%d, %d)\n", robot->x, robot->y);
            } else {
                printf("Can't move Right, out of bounds!\n");
            }
            break;
        default:
            printf("Invalid command! Use 'w', 'a', 's', 'd' for movement.\n");
    }
}

void controlRobot(Robot *robot) {
    char command;
    while (1) {
        displayArena(robot);
        printf("Enter command (w/a/s/d to move, q to quit): ");
        command = getchar();
        getchar(); // To consume the newline character

        if (command == 'q') {
            printf("Shutting down robot control. Goodbye!\n");
            break;
        }

        moveRobot(robot, command);
    }
}

int main() {
    Robot myRobot;
    initializeRobot(&myRobot);
    controlRobot(&myRobot);
    
    return 0;
}