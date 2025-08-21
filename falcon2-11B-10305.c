//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void generateMaze(int maze[10][10], int startX, int startY) {
    int rows = 10;
    int cols = 10;
    int r, c;

    // Generate a random start position
    startX = rand() % rows;
    startY = rand() % cols;

    // Set the start position to 0
    maze[startX][startY] = 0;

    // Iterate over the maze
    for (r = 0; r < rows; r++) {
        for (c = 0; c < cols; c++) {
            // Check if the current cell is the start cell
            if (maze[r][c] == 0) {
                // Check if the cell is connected to the start cell
                if (isConnected(maze, r, c, startX, startY)) {
                    // Mark the cell as visited
                    maze[r][c] = 1;
                }
            }
        }
    }
}

int isConnected(int maze[10][10], int r, int c, int startX, int startY) {
    int rows = 10;
    int cols = 10;
    int rr, cc;

    // Check if the current cell is within the bounds of the maze
    if (r >= 0 && r < rows && c >= 0 && c < cols) {
        // Check if the current cell is the start cell
        if (maze[r][c] == 0) {
            // Check if the current cell is connected to the start cell
            if (maze[startX][startY] == 0) {
                return 0;
            }
        }
    }
    return 1;
}

int main() {
    int maze[10][10];
    int startX = 0;
    int startY = 0;

    // Generate a maze
    generateMaze(maze, startX, startY);

    // Print the maze
    for (int r = 0; r < 10; r++) {
        for (int c = 0; c < 10; c++) {
            if (maze[r][c] == 0) {
                printf(" ");
            } else {
                printf("#");
            }
        }
        printf("\n");
    }

    return 0;
}