//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a maze
void generateMaze(int* maze, int rows, int cols) {
    int i, j, k;

    // Initialize the maze with 1s to represent walls
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            maze[i * cols + j] = 1;
        }
    }

    // Connect the start and end points
    maze[0] = 0;
    maze[rows - 1] = 0;
    maze[rows - 1 * cols + 0] = 0;

    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            if (maze[i * cols + j] == 1) {
                // Choose a random direction
                k = rand() % 4;
                switch (k) {
                    case 0:
                        // North
                        if (i > 0 && maze[i - 1 * cols + j] == 1) {
                            maze[i * cols + j] = 0;
                            maze[i - 1 * cols + j] = 1;
                        }
                        break;
                    case 1:
                        // East
                        if (j < cols - 1 && maze[i * cols + j + 1] == 1) {
                            maze[i * cols + j] = 0;
                            maze[i * cols + j + 1] = 1;
                        }
                        break;
                    case 2:
                        // South
                        if (i < rows - 1 && maze[i + 1 * cols + j] == 1) {
                            maze[i * cols + j] = 0;
                            maze[i + 1 * cols + j] = 1;
                        }
                        break;
                    case 3:
                        // West
                        if (j > 0 && maze[i * cols + j - 1] == 1) {
                            maze[i * cols + j] = 0;
                            maze[i * cols + j - 1] = 1;
                        }
                        break;
                }
            }
        }
    }
}

// Function to print the maze
void printMaze(int* maze, int rows, int cols) {
    int i, j;

    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            if (maze[i * cols + j] == 1) {
                printf(" 1 ");
            } else {
                printf(" 0 ");
            }
        }
        printf("\n");
    }
}

int main() {
    // Generate a 10x10 maze
    int maze[100];
    int rows = 10;
    int cols = 10;
    generateMaze(maze, rows, cols);

    // Print the maze
    printf("Maze: \n");
    printMaze(maze, rows, cols);

    return 0;
}