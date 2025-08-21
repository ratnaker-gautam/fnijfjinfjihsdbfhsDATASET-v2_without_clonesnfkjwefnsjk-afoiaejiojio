//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define GRID_SIZE 5

typedef struct {
    int x;
    int y;
} Robot;

void print_grid(Robot robot) {
    system("clear"); // Clear the console (Linux)
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (i == robot.y && j == robot.x) {
                printf("[R] "); // Robot's position
            } else {
                printf("[ ] ");
            }
        }
        printf("\n");
    }
    printf("Use WASD to move the robot (W=up, A=left, S=down, D=right) or Q to quit!\n");
}

void move_robot(Robot *robot, char direction) {
    switch(direction) {
        case 'w':
            if (robot->y > 0) {
                robot->y--;
            }
            break;
        case 'a':
            if (robot->x > 0) {
                robot->x--;
            }
            break;
        case 's':
            if (robot->y < GRID_SIZE - 1) {
                robot->y++;
            }
            break;
        case 'd':
            if (robot->x < GRID_SIZE - 1) {
                robot->x++;
            }
            break;
        default:
            printf("Invalid command! Use WASD to move.\n");
    }
}

int main() {
    Robot robot = {0, 0}; // Start at the top-left corner
    char command;

    printf("Welcome to the Robot Movement Simulator!\n");
    printf("Navigate your robot through the grid using WASD keys.\n");

    while (1) {
        print_grid(robot);
        command = getchar();
        while(getchar() != '\n'); // Clear input buffer

        if (command == 'q' || command == 'Q') {
            printf("Thanks for playing! The robot is powering down...\n");
            break;
        }

        move_robot(&robot, command);
        usleep(500000); // Sleep for half a second for smoother control
    }

    return 0;
}