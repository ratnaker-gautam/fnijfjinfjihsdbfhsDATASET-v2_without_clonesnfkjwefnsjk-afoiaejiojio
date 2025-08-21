//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

int maze[ROWS][COLS];

void generateMaze() {
    int i, j;

    // Initialize the maze to all walls
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            maze[i][j] = 1;
        }
    }

    // Create the starting point
    maze[0][0] = 0;

    // Create the ending point
    maze[ROWS - 1][COLS - 1] = 0;

    // Create the maze recursively
    generateMazeRecursive(1, 1);
}

void generateMazeRecursive(int row, int col) {
    int directions[4] = {0, 1, 2, 3};
    int i, j;

    // Shuffle the directions array to randomize the order in which we try them
    for (i = 0; i < 4; i++) {
        j = rand() % 4;

        int temp = directions[i];
        directions[i] = directions[j];
        directions[j] = temp;
    }

    // Try each direction in the shuffled order
    for (i = 0; i < 4; i++) {
        int newRow = row;
        int newCol = col;

        switch (directions[i]) {
            case 0: // North
                newRow--;
                break;
            case 1: // East
                newCol++;
                break;
            case 2: // South
                newRow++;
                break;
            case 3: // West
                newCol--;
                break;
        }

        // If the new position is within the bounds of the maze and is a wall, then we can move there
        if (newRow >= 0 && newRow < ROWS && newCol >= 0 && newCol < COLS && maze[newRow][newCol] == 1) {
            // Carve out the path
            maze[row][col] = 0;
            maze[newRow][newCol] = 0;

            // Recursively generate the maze from the new position
            generateMazeRecursive(newRow, newCol);
        }
    }
}

void printMaze() {
    int i, j;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (maze[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate the maze
    generateMaze();

    // Print the maze
    printMaze();

    return 0;
}