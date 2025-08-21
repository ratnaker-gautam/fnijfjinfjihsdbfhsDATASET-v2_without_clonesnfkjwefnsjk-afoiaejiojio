//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to print the maze
void printMaze(int maze[][100], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (maze[i][j] == 1)
                printf("X");
            else
                printf(" ");
        }
        printf("\n");
    }
}

// Function to generate the maze
void generateMaze(int maze[][100], int rows, int cols) {
    int i, j;
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            maze[i][j] = rand() % 2;
        }
    }

    // Fill in the walls
    for (i = 0; i < rows - 1; i++) {
        for (j = 0; j < cols - 1; j++) {
            if (maze[i][j] == 1 && maze[i][j + 1] == 0)
                maze[i][j + 1] = 1;
            if (maze[i][j] == 1 && maze[i + 1][j] == 0)
                maze[i + 1][j] = 1;
            if (maze[i][j] == 1 && maze[i + 1][j + 1] == 0)
                maze[i + 1][j + 1] = 1;
        }
    }
}

int main() {
    int rows = 10, cols = 10;
    srand(time(NULL));
    int maze[rows][cols];

    // Generate the maze
    generateMaze(maze, rows, cols);

    // Print the maze
    printf("Maze: \n");
    printMaze(maze, rows, cols);

    return 0;
}