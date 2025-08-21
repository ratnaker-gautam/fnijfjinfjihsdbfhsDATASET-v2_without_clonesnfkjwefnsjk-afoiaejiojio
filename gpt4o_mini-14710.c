//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define GRID_SIZE 10
#define START_POSITION 'S'
#define TARGET_POSITION 'T'
#define EMPTY_SPACE '.'

// Define the robot movement directions
typedef enum {
    UP,
    DOWN,
    LEFT,
    RIGHT,
    TOTAL_DIRECTIONS
} Direction;

// Structure representing the robot's state
typedef struct {
    int x;
    int y;
    char grid[GRID_SIZE][GRID_SIZE];
} Robot;

// Function to initialize the grid with the starting position and target position
void initializeGrid(Robot* robot, int startX, int startY, int targetX, int targetY) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            robot->grid[i][j] = EMPTY_SPACE;
        }
    }
    robot->grid[startX][startY] = START_POSITION;
    robot->grid[targetX][targetY] = TARGET_POSITION;
    robot->x = startX;
    robot->y = startY;
}

// Function to print the grid
void printGrid(Robot* robot) {
    printf("\nCurrent Grid:\n");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (i == robot->x && j == robot->y) {
                printf("%c ", START_POSITION);
            } else {
                printf("%c ", robot->grid[i][j]);
            }
        }
        printf("\n");
    }
}

// Function to move the robot in a given direction
int moveRobot(Robot* robot, Direction direction) {
    int newX = robot->x;
    int newY = robot->y;

    switch(direction) {
        case UP: newX--; break;
        case DOWN: newX++; break;
        case LEFT: newY--; break;
        case RIGHT: newY++; break;
        default: return 0;
    }

    // Check boundaries
    if (newX >= 0 && newX < GRID_SIZE && newY >= 0 && newY < GRID_SIZE) {
        robot->x = newX;
        robot->y = newY;
        return 1; // Move successful
    }
    return 0; // Move failed (out of bounds)
}

// Function to check if the robot has reached the target
int isAtTarget(Robot* robot) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (robot->grid[i][j] == TARGET_POSITION && robot->x == i && robot->y == j) {
                return 1; // Robot is at the target
            }
        }
    }
    return 0; // Robot is not at the target
}

// Main function
int main() {
    Robot robot;
    int startX = 0, startY = 0, targetX = 5, targetY = 5;

    initializeGrid(&robot, startX, startY, targetX, targetY);
    printGrid(&robot);

    char command;
    printf("Control the robot (w=up, s=down, a=left, d=right, q=quit):\n");

    while (1) {
        scanf(" %c", &command);

        switch(command) {
            case 'w': moveRobot(&robot, UP); break;
            case 's': moveRobot(&robot, DOWN); break;
            case 'a': moveRobot(&robot, LEFT); break;
            case 'd': moveRobot(&robot, RIGHT); break;
            case 'q': 
                printf("Quitting the simulation.\n"); 
                return 0;
            default: 
                printf("Invalid command! Please use w, s, a, d or q.\n");
        }

        printGrid(&robot);

        if (isAtTarget(&robot)) {
            printf("Congratulations! You've reached the target!\n");
            break;
        }
    }

    return 0;
}