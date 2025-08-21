//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define GRID_SIZE 10
#define EMPTY ' '
#define ROBOT 'R'
#define OBSTACLE 'X'

typedef struct {
    int x;
    int y;
} Position;

char grid[GRID_SIZE][GRID_SIZE];
Position robotPos;

void initializeGrid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = EMPTY;
        }
    }

    // Randomly place some obstacles
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (rand() % 5 == 0) { // 20% chance of obstacle
                grid[i][j] = OBSTACLE;
            }
        }
    }

    // Initialize robot position
    robotPos.x = rand() % GRID_SIZE;
    robotPos.y = rand() % GRID_SIZE;
    grid[robotPos.x][robotPos.y] = ROBOT;
}

void printGrid() {
    system("clear"); // Clear the console for better visualization
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
    printf("Robot Position: (%d, %d)\n", robotPos.x, robotPos.y);
}

int isMoveValid(int newX, int newY) {
    return newX >= 0 && newX < GRID_SIZE && newY >= 0 && newY < GRID_SIZE && grid[newX][newY] != OBSTACLE;
}

void moveRobot(int newX, int newY) {
    if (isMoveValid(newX, newY)) {
        grid[robotPos.x][robotPos.y] = EMPTY; // Clear the old position
        robotPos.x = newX;
        robotPos.y = newY;
        grid[robotPos.x][robotPos.y] = ROBOT; // Update the new position
    } else {
        printf("Invalid move to (%d, %d). Obstacle detected!\n", newX, newY);
    }
}

void randomMovement() {
    int direction = rand() % 4; // 0: up, 1: down, 2: left, 3: right

    switch (direction) {
        case 0: moveRobot(robotPos.x - 1, robotPos.y); break; // Move up
        case 1: moveRobot(robotPos.x + 1, robotPos.y); break; // Move down
        case 2: moveRobot(robotPos.x, robotPos.y - 1); break; // Move left
        case 3: moveRobot(robotPos.x, robotPos.y + 1); break; // Move right
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    initializeGrid();

    while (1) {
        printGrid();
        randomMovement();
        sleep(1); // Delay for 1 second for visibility
    }

    return 0;
}