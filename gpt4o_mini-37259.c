//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>

#define GRID_SIZE 10
#define OBSTACLE 'X'
#define EMPTY ' '
#define ROBOT 'R'

// Structure to represent the robot's position
typedef struct {
    int x;
    int y;
} Position;

// Function prototypes
void initializeGrid(char grid[GRID_SIZE][GRID_SIZE]);
void displayGrid(char grid[GRID_SIZE][GRID_SIZE]);
bool moveRobot(char grid[GRID_SIZE][GRID_SIZE], Position *robotPos, const char *direction);
bool isMoveValid(char grid[GRID_SIZE][GRID_SIZE], Position *robotPos, const char *direction);
void placeObstacles(char grid[GRID_SIZE][GRID_SIZE], int numObstacles);

int main() {
    char grid[GRID_SIZE][GRID_SIZE];
    Position robotPos = {0, 0};

    // Initialize the grid and place the robot
    initializeGrid(grid);
    grid[robotPos.x][robotPos.y] = ROBOT;

    // Place a few obstacles
    placeObstacles(grid, 10);

    // Display the initial state of the grid
    displayGrid(grid);

    char command[10];
    while (true) {
        printf("Enter move command (up, down, left, right) or 'exit' to quit: ");
        scanf("%s", command);

        if (strcmp(command, "exit") == 0) {
            break;
        }

        if (!moveRobot(grid, &robotPos, command)) {
            printf("Invalid move! Please try again.\n");
        } else {
            displayGrid(grid);
        }
    }

    printf("Exiting program.\n");
    return 0;
}

// Function to initialize the grid with empty spaces
void initializeGrid(char grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = EMPTY;
        }
    }
}

// Function to display the grid
void displayGrid(char grid[GRID_SIZE][GRID_SIZE]) {
    printf("\nCurrent Grid:\n");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

// Function to move the robot in a specified direction
bool moveRobot(char grid[GRID_SIZE][GRID_SIZE], Position *robotPos, const char *direction) {
    if (isMoveValid(grid, robotPos, direction)) {
        // Clear the robot's current position
        grid[robotPos->x][robotPos->y] = EMPTY;

        // Update the robot's position based on direction
        if (strcmp(direction, "up") == 0) {
            robotPos->x--;
        } else if (strcmp(direction, "down") == 0) {
            robotPos->x++;
        } else if (strcmp(direction, "left") == 0) {
            robotPos->y--;
        } else if (strcmp(direction, "right") == 0) {
            robotPos->y++;
        }

        // Place the robot at the new position
        grid[robotPos->x][robotPos->y] = ROBOT;
        return true;
    }
    return false;
}

// Function to check if the move is valid
bool isMoveValid(char grid[GRID_SIZE][GRID_SIZE], Position *robotPos, const char *direction) {
    int newX = robotPos->x;
    int newY = robotPos->y;

    if (strcmp(direction, "up") == 0) {
        newX--;
    } else if (strcmp(direction, "down") == 0) {
        newX++;
    } else if (strcmp(direction, "left") == 0) {
        newY--;
    } else if (strcmp(direction, "right") == 0) {
        newY++;
    } else {
        return false; // Invalid direction
    }

    // Check if new position is within grid bounds and not an obstacle
    return (newX >= 0 && newX < GRID_SIZE && newY >= 0 && newY < GRID_SIZE && grid[newX][newY] != OBSTACLE);
}

// Function to place obstacles randomly on the grid
void placeObstacles(char grid[GRID_SIZE][GRID_SIZE], int numObstacles) {
    int placed = 0;
    srand(time(NULL));

    while (placed < numObstacles) {
        int x = rand() % GRID_SIZE;
        int y = rand() % GRID_SIZE;

        // Place an obstacle if the spot is empty and not the robot's starting position
        if (grid[x][y] == EMPTY && !(x == 0 && y == 0)) {
            grid[x][y] = OBSTACLE;
            placed++;
        }
    }
}