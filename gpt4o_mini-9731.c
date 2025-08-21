//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> // For usleep
#include <string.h>

#define GRID_SIZE 10

typedef struct {
    int x;
    int y;
} Robot;

void print_grid(Robot *robot) {
    system("clear");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (i == robot->y && j == robot->x) {
                printf("🤖 "); // Robot emoji
            } else {
                printf(" . "); // Empty space
            }
        }
        printf("\n");
    }
    printf("Robot is at (%d, %d)!\n", robot->x, robot->y);
}

void move_robot(Robot *robot, const char *direction) {
    if (strcmp(direction, "UP") == 0 && robot->y > 0) {
        robot->y--;
        printf("Going up! 🆙\n");
    } else if (strcmp(direction, "DOWN") == 0 && robot->y < GRID_SIZE - 1) {
        robot->y++;
        printf("Going down! 🆗\n");
    } else if (strcmp(direction, "LEFT") == 0 && robot->x > 0) {
        robot->x--;
        printf("Going left! 🆖\n");
    } else if (strcmp(direction, "RIGHT") == 0 && robot->x < GRID_SIZE - 1) {
        robot->x++;
        printf("Going right! 🆕\n");
    } else {
        printf("Oops! Can't move that way. ☹️\n");
    }
}

int main() {
    Robot robot = { 0, 0 };
    char command[10];

    printf("✨ Welcome to the Happy Robot Simulator! ✨\n");
    printf("Use the commands: UP, DOWN, LEFT, RIGHT to move the robot.\n");
    printf("Type 'EXIT' to end the program. Let's get moving! 🚀\n");

    while (1) {
        print_grid(&robot);
        printf("Enter your command: ");
        scanf("%s", command);
        
        if (strcmp(command, "EXIT") == 0) {
            printf("Goodbye! Thank you for playing! 😊\n");
            break;
        }

        move_robot(&robot, command);
        
        // Sleep for a while to simulate the robot processing time
        usleep(500000); // 0.5 seconds
    }

    return 0;
}