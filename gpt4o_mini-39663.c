//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>
#include <fcntl.h>

#define GRID_SIZE 5
#define EMPTY '.'
#define OBSTACLE '#'
#define ROBOT 'R'

typedef struct {
    int x;
    int y;
} Position;

void initializeGrid(char grid[GRID_SIZE][GRID_SIZE], Position* robot) {
    // Clear the grid
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = EMPTY;
        }
    }

    // Place the robot at the starting position
    robot->x = 0;
    robot->y = 0;
    grid[robot->x][robot->y] = ROBOT;

    // Place obstacles
    grid[1][1] = OBSTACLE;
    grid[2][2] = OBSTACLE;
    grid[3][3] = OBSTACLE;
}

void printGrid(char grid[GRID_SIZE][GRID_SIZE]) {
    system("clear"); // Clear the terminal screen
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
}

bool moveRobot(char grid[GRID_SIZE][GRID_SIZE], Position* robot, int newX, int newY) {
    // Check if the move is within bounds
    if (newX < 0 || newX >= GRID_SIZE || newY < 0 || newY >= GRID_SIZE) {
        return false;
    }

    // Check if the new position is not an obstacle
    if (grid[newX][newY] == OBSTACLE) {
        return false;
    }

    // Move the robot
    grid[robot->x][robot->y] = EMPTY; // Clear current position
    robot->x = newX;
    robot->y = newY;
    grid[robot->x][robot->y] = ROBOT; // Update new position

    return true;
}

void displayInstructions() {
    printf("Control the robot using the following commands:\n");
    printf("w - Move up\n");
    printf("s - Move down\n");
    printf("a - Move left\n");
    printf("d - Move right\n");
    printf("q - Quit\n");
}

int main() {
    char grid[GRID_SIZE][GRID_SIZE];
    Position robot;
    char command;

    initializeGrid(grid, &robot);
    displayInstructions();

    while (true) {
        printGrid(grid);
        printf("Enter command: ");
        command = getchar();
        getchar(); // Consume newline character
        
        int newX = robot.x;
        int newY = robot.y;

        switch (command) {
            case 'w':
                newX--;
                break;
            case 's':
                newX++;
                break;
            case 'a':
                newY--;
                break;
            case 'd':
                newY++;
                break;
            case 'q':
                printf("Quitting program...\n");
                exit(0);
            default:
                printf("Invalid command. Please try again.\n");
                continue; // Skip the rest of the loop
        }

        if (!moveRobot(grid, &robot, newX, newY)) {
            printf("Invalid move! Try a different direction.\n");
        }
    }

    return 0;
}