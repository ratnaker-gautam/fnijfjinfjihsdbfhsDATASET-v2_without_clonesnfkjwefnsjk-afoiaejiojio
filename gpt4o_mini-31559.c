//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>

#define GRID_SIZE 5

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position pos;
} Robot;

void initializeRobot(Robot *robot) {
    robot->pos.x = 0; // Starting X position
    robot->pos.y = 0; // Starting Y position
}

void displayPosition(Robot robot) {
    printf("Robot is at position (%d, %d)\n", robot.pos.x, robot.pos.y);
}

void moveForward(Robot *robot) {
    if (robot->pos.y < GRID_SIZE - 1) {
        robot->pos.y++;
        printf("Moved forward.\n");
    } else {
        printf("Cannot move forward; at the top edge of the grid.\n");
    }
}

void moveBackward(Robot *robot) {
    if (robot->pos.y > 0) {
        robot->pos.y--;
        printf("Moved backward.\n");
    } else {
        printf("Cannot move backward; at the bottom edge of the grid.\n");
    }
}

void moveLeft(Robot *robot) {
    if (robot->pos.x > 0) {
        robot->pos.x--;
        printf("Moved left.\n");
    } else {
        printf("Cannot move left; at the left edge of the grid.\n");
    }
}

void moveRight(Robot *robot) {
    if (robot->pos.x < GRID_SIZE - 1) {
        robot->pos.x++;
        printf("Moved right.\n");
    } else {
        printf("Cannot move right; at the right edge of the grid.\n");
    }
}

void showCommands() {
    printf("Commands:\n");
    printf("w - Move Forward\n");
    printf("s - Move Backward\n");
    printf("a - Move Left\n");
    printf("d - Move Right\n");
    printf("q - Quit\n");
}

int main() {
    Robot robot;
    initializeRobot(&robot);
    char command;

    printf("Welcome to the Robot Movement Control System!\n");
    showCommands();
    displayPosition(robot);

    while (1) {
        printf("Enter command: ");
        command = getchar();
        while (getchar() != '\n'); // Clear input buffer

        switch (command) {
            case 'w':
                moveForward(&robot);
                break;
            case 's':
                moveBackward(&robot);
                break;
            case 'a':
                moveLeft(&robot);
                break;
            case 'd':
                moveRight(&robot);
                break;
            case 'q':
                printf("Exiting program...\n");
                exit(0);
            default:
                printf("Invalid command. Please try again.\n");
                continue;
        }
        displayPosition(robot);
    }
    
    return 0;
}