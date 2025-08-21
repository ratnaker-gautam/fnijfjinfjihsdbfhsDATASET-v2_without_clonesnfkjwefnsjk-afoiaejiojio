//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void printMaze(int maze[][20], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%3d", maze[i][j]);
        }
        printf("\n");
    }
}

void createMaze(int maze[][20], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            maze[i][j] = 0;
        }
    }

    int startRow = rand() % rows;
    int startCol = rand() % cols;

    maze[startRow][startCol] = 1;

    int visited[20][20] = {0};

    int currentRow = startRow;
    int currentCol = startCol;

    while (currentRow!= -1 && currentCol!= -1) {
        int nextRow = -1;
        int nextCol = -1;

        for (int k = 0; k < 4; k++) {
            int newRow = currentRow + k;
            int newCol = currentCol + k;

            if (newRow >= 0 && newRow < rows && newCol >= 0 && newCol < cols) {
                if (maze[newRow][newCol] == 0 &&!visited[newRow][newCol]) {
                    visited[newRow][newCol] = 1;
                    nextRow = newRow;
                    nextCol = newCol;
                }
            }
        }

        if (nextRow!= -1) {
            currentRow = nextRow;
            currentCol = nextCol;
        } else {
            break;
        }
    }
}

int main() {
    srand(time(NULL));

    int rows = 10;
    int cols = 10;

    int maze[rows][cols];
    createMaze(maze, rows, cols);

    printMaze(maze, rows, cols);

    return 0;
}