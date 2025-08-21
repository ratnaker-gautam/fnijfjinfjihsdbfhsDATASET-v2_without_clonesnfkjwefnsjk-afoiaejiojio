//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define GRID_SIZE 10
#define EMPTY ' '
#define ROBOT 'R'
#define TARGET 'T'
#define OBSTACLE 'X'

char grid[GRID_SIZE][GRID_SIZE];
int robot_x, robot_y;

// Function to initialize the grid
void initializeGrid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = EMPTY;
        }
    }
    robot_x = GRID_SIZE / 2; // Start robot in the middle
    robot_y = GRID_SIZE / 2; // Start robot in the middle
    grid[robot_x][robot_y] = ROBOT;

    // Place a target
    grid[GRID_SIZE - 1][GRID_SIZE - 1] = TARGET;

    // Place some obstacles
    grid[1][1] = OBSTACLE;
    grid[3][4] = OBSTACLE;
    grid[5][7] = OBSTACLE;
}

// Function to print the grid
void printGrid() {
    system("clear"); // For Linux based systems
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
}

// Function to check if the move is valid
int isMoveValid(int x, int y) {
    if (x < 0 || x >= GRID_SIZE || y < 0 || y >= GRID_SIZE) {
        return 0; // Move is out of bounds
    }
    if (grid[x][y] == OBSTACLE) {
        return 0; // Move is blocked by an obstacle
    }
    return 1; // Move is valid
}

// Function to move the robot
void moveRobot(char direction) {
    int new_x = robot_x;
    int new_y = robot_y;

    // Update coordinates based on direction
    if (direction == 'w') new_x--; // Move up
    if (direction == 's') new_x++; // Move down
    if (direction == 'a') new_y--; // Move left
    if (direction == 'd') new_y++; // Move right
    
    // Check if the new move is valid
    if (isMoveValid(new_x, new_y)) {
        grid[robot_x][robot_y] = EMPTY; // Clear the old position
        robot_x = new_x; // Update robot's position
        robot_y = new_y; // Update robot's position
        grid[robot_x][robot_y] = ROBOT; // Set the new position
    } else {
        printf("Invalid move! Try again.\n");
    }
}

// Function to check if the robot has reached the target
int checkWin() {
    return robot_x == GRID_SIZE - 1 && robot_y == GRID_SIZE - 1;
}

// Main function
int main() {
    char command;
    initializeGrid();

    printf("Welcome to the Robot Movement Control!\n");
    printf("Use 'w' to move up, 's' to move down, 'a' to move left, 'd' to move right.\n");
    printf("Reach the target (T) to win the game!\n");

    while (1) {
        printGrid();
        if (checkWin()) {
            printf("Congratulations! You've reached the target!\n");
            break;
        }

        printf("Enter your command (w/a/s/d): ");
        
        // Wait for user input
        command = getchar();
        while(getchar() != '\n'); // Clear the input buffer

        moveRobot(command);
    }

    return 0;
}