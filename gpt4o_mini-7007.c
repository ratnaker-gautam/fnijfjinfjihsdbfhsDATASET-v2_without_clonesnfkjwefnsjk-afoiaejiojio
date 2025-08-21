//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAZE_SIZE 21

typedef enum { WALL, PATH } Cell;

void initializeMaze(Cell maze[MAZE_SIZE][MAZE_SIZE]);
void generateMaze(Cell maze[MAZE_SIZE][MAZE_SIZE], int x, int y);
void printMaze(Cell maze[MAZE_SIZE][MAZE_SIZE]);
void clearScreen();

int main() {
    Cell maze[MAZE_SIZE][MAZE_SIZE];

    initializeMaze(maze);
    generateMaze(maze, 1, 1);

    clearScreen();
    printMaze(maze);

    return 0;
}

// Initialize the maze with walls and paths
void initializeMaze(Cell maze[MAZE_SIZE][MAZE_SIZE]) {
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            if (i % 2 == 0 || j % 2 == 0) {
                maze[i][j] = WALL;  // Create boundaries of walls
            } else {
                maze[i][j] = PATH;  // Paths are represented by PATH
            }
        }
    }
}

// Recursive function to generate the maze using depth-first search
void generateMaze(Cell maze[MAZE_SIZE][MAZE_SIZE], int x, int y) {
    int directions[4][2] = { {2, 0}, {-2, 0}, {0, 2}, {0, -2} };
    // Randomly shuffle the directions
    for (int i = 0; i < 4; i++) {
        int randIndex = rand() % 4;
        int temp[2] = { directions[i][0], directions[i][1] };
        directions[i][0] = directions[randIndex][0];
        directions[i][1] = directions[randIndex][1];
        directions[randIndex][0] = temp[0];
        directions[randIndex][1] = temp[1];
    }

    for (int i = 0; i < 4; i++) {
        int newX = x + directions[i][0];
        int newY = y + directions[i][1];

        // Check if the new coordinates are within bounds
        if (newX > 0 && newX < MAZE_SIZE && newY > 0 && newY < MAZE_SIZE &&
            maze[newX][newY] == PATH) {
            maze[x + directions[i][0] / 2][y + directions[i][1] / 2] = PATH;
            generateMaze(maze, newX, newY);
        }
    }
}

// Print the maze to the console
void printMaze(Cell maze[MAZE_SIZE][MAZE_SIZE]) {
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            if (maze[i][j] == WALL) {
                printf("##");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

// Clear the console screen
void clearScreen() {
    // Use ANSI escape code to clear the screen
    printf("\033[H\033[J");
}