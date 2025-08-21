//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a maze
void generateMaze(int rows, int cols) {
    // Create a 2D array to store the maze
    int maze[rows][cols];

    // Create a 2D array to store the start and end points
    int start[2] = {0, 0};
    int end[2] = {rows-1, cols-1};

    // Generate the maze
    int i, j;
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            // Check if current position is start or end point
            if (i == start[0] && j == start[1]) {
                maze[i][j] = 1;
            }
            if (i == end[0] && j == end[1]) {
                maze[i][j] = 2;
            }
            else {
                // Choose a random direction to go
                int r = rand() % 4;
                if (r == 0) {
                    // Go up
                    if (i == 0 || maze[i-1][j] == 2) {
                        maze[i][j] = 2;
                    }
                }
                else if (r == 1) {
                    // Go right
                    if (j == cols-1 || maze[i][j+1] == 2) {
                        maze[i][j] = 2;
                    }
                }
                else if (r == 2) {
                    // Go down
                    if (i == rows-1 || maze[i+1][j] == 2) {
                        maze[i][j] = 2;
                    }
                }
                else {
                    // Go left
                    if (j == 0 || maze[i][j-1] == 2) {
                        maze[i][j] = 2;
                    }
                }
            }
        }
    }

    // Print the maze
    printf("Maze:\n");
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            printf("%d ", maze[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Set the size of the maze
    int rows = 10, cols = 10;

    // Generate a maze
    generateMaze(rows, cols);

    return 0;
}