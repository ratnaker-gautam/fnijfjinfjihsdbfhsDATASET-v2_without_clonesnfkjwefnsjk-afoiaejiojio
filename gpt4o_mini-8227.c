//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>

#define GRID_SIZE 10

typedef struct {
    int x;
    int y;
} Position;

void initializeGrid(char grid[GRID_SIZE][GRID_SIZE], Position *robot) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = '.';
        }
    }
    grid[robot->y][robot->x] = 'R';  // 'R' represents the robot
}

void printGrid(char grid[GRID_SIZE][GRID_SIZE]) {
    printf("\n");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

void moveRobot(char grid[GRID_SIZE][GRID_SIZE], Position *robot, int newX, int newY) {
    // Check for boundary conditions
    if (newX >= 0 && newX < GRID_SIZE && newY >= 0 && newY < GRID_SIZE) {
        grid[robot->y][robot->x] = '.';  // Clear the old position
        robot->x = newX;                  // Update position
        robot->y = newY;
        grid[robot->y][robot->x] = 'R';  // Set the new position
    } else {
        printf("Move out of bounds! Please try again.\n");
    }
}

void getCommandAndMove(char grid[GRID_SIZE][GRID_SIZE], Position *robot) {
    char command;
    printf("Enter command (W/A/S/D for Up/Left/Down/Right, Q to Quit): ");
    while (1) {
        command = getchar();
        while (getchar() != '\n');  // Clear the input buffer
        
        if (command == 'Q' || command == 'q') {
            printf("Exiting program.\n");
            exit(0);
        }
        
        switch (command) {
            case 'W':
            case 'w':
                moveRobot(grid, robot, robot->x, robot->y - 1); // Move Up
                break;
            case 'S':
            case 's':
                moveRobot(grid, robot, robot->x, robot->y + 1); // Move Down
                break;
            case 'A':
            case 'a':
                moveRobot(grid, robot, robot->x - 1, robot->y); // Move Left
                break;
            case 'D':
            case 'd':
                moveRobot(grid, robot, robot->x + 1, robot->y); // Move Right
                break;
            default:
                printf("Invalid command! Use W, A, S, D or Q.\n");
        }
        
        printGrid(grid);
        printf("Enter command (W/A/S/D for Up/Left/Down/Right, Q to Quit): ");
    }
}

int main() {
    char grid[GRID_SIZE][GRID_SIZE];
    Position robot = {GRID_SIZE / 2, GRID_SIZE / 2};  // Start the robot in the center of the grid
    
    initializeGrid(grid, &robot);
    printGrid(grid);
    
    getCommandAndMove(grid, &robot);

    return 0;
}