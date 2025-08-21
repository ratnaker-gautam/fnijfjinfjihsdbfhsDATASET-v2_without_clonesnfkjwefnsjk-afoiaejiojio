//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define GRID_SIZE 10

typedef struct {
    int x;
    int y;
} Robot;

void initializeRobot(Robot *robot) {
    robot->x = GRID_SIZE / 2;
    robot->y = GRID_SIZE / 2;
}

void displayGrid(Robot robot) {
    system("clear");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (i == robot.y && j == robot.x) {
                printf("R ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
}

void moveRobot(Robot *robot, char direction) {
    switch (direction) {
        case 'w':
            if (robot->y > 0) robot->y--;
            break;
        case 's':
            if (robot->y < GRID_SIZE - 1) robot->y++;
            break;
        case 'a':
            if (robot->x > 0) robot->x--;
            break;
        case 'd':
            if (robot->x < GRID_SIZE - 1) robot->x++;
            break;
        default:
            printf("Invalid direction! Use 'w', 'a', 's', 'd' only.\n");
    }
}

void changeShape(Robot *robot, char shape) {
    // Represent robot shape changes based on character input
    switch (shape) {
        case '1':
            printf("Forming square shape...\n");
            break;
        case '2':
            printf("Morphing into triangle...\n");
            break;
        case '3':
            printf("Shaping into circle...\n");
            break;
        default:
            printf("Unknown shape! No transformation.\n");
    }
}

int main() {
    Robot robot;
    char action;

    initializeRobot(&robot);

    while (1) {
        displayGrid(robot);
        printf("Move the robot (w/a/s/d) or change shape (1/2/3), or q to quit: ");
        action = getchar();
        
        // Clear stdin buffer after reading a command
        while (getchar() != '\n');

        if (action == 'q') {
            printf("Quitting program...\n");
            break;
        } else if (action == '1' || action == '2' || action == '3') {
            changeShape(&robot, action);
        } else {
            moveRobot(&robot, action);
        }

        usleep(500000); // Sleep for 0.5 seconds for better viewing
    }

    return 0;
}