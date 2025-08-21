//Falcon2-11B DATASET v1.0 Category: Maze Route Finder ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to read the maze from a file
int readMaze(char* filename, int** maze, int* numRows, int* numCols) {
    FILE* fp = fopen(filename, "r");
    if (fp == NULL) {
        fprintf(stderr, "Error opening file %s\n", filename);
        return -1;
    }

    char line[256];
    int row = 0;
    int col = 0;
    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (line[0] == '\n') {
            continue;
        }

        for (int i = 0; line[i]!= '\0'; i++) {
            if (line[i] == '0') {
                maze[row][col] = 0;
            } else if (line[i] == '1') {
                maze[row][col] = 1;
            } else {
                fprintf(stderr, "Invalid character '%c' in maze file\n", line[i]);
                return -1;
            }

            col++;
        }

        if (row == *numRows) {
            (*numRows)++;
        }

        row++;
        col = 0;
    }

    fclose(fp);

    return 0;
}

// Function to find the route in the maze
int findRoute(int** maze, int numRows, int numCols, int startRow, int startCol, int endRow, int endCol) {
    if (startRow == endRow && startCol == endCol) {
        return 1; // Route found
    }

    int visited[numRows][numCols];
    memset(visited, 0, sizeof(visited));
    visited[startRow][startCol] = 1;

    int currentRow = startRow;
    int currentCol = startCol;

    int steps = 0;

    while (currentRow!= endRow || currentCol!= endCol) {
        if (maze[currentRow][currentCol] == 1) {
            break;
        }

        steps++;

        int direction = 0;
        if (currentCol > 0 && maze[currentRow][currentCol - 1] == 0) {
            direction |= 1;
        }
        if (currentRow > 0 && maze[currentRow - 1][currentCol] == 0) {
            direction |= 2;
        }
        if (currentCol < numCols - 1 && maze[currentRow][currentCol + 1] == 0) {
            direction |= 4;
        }
        if (currentRow < numRows - 1 && maze[currentRow + 1][currentCol] == 0) {
            direction |= 8;
        }

        int nextRow = currentRow;
        int nextCol = currentCol;

        if (direction & 1) {
            nextCol--;
        }
        if (direction & 2) {
            nextRow--;
        }
        if (direction & 4) {
            nextCol++;
        }
        if (direction & 8) {
            nextRow++;
        }

        if (nextRow < 0 || nextRow >= numRows || nextCol < 0 || nextCol >= numCols) {
            break;
        }

        if (visited[nextRow][nextCol] == 0) {
            visited[nextRow][nextCol] = 1;
            currentRow = nextRow;
            currentCol = nextCol;
        }
    }

    return steps;
}

int main() {
    int numRows, numCols;
    char* filename = "maze.txt";

    int** maze = malloc(numRows * sizeof(int*));
    for (int i = 0; i < numRows; i++) {
        maze[i] = malloc(numCols * sizeof(int));
    }

    if (readMaze(filename, maze, &numRows, &numCols)!= 0) {
        return 1;
    }

    int startRow = 0;
    int startCol = 0;
    int endRow = numRows - 1;
    int endCol = numCols - 1;

    int routeSteps = findRoute(maze, numRows, numCols, startRow, startCol, endRow, endCol);

    printf("Route steps: %d\n", routeSteps);

    for (int i = 0; i < numRows; i++) {
        for (int j = 0; j < numCols; j++) {
            printf("%d ", maze[i][j]);
        }
        printf("\n");
    }

    free(maze[0]);
    for (int i = 1; i < numRows; i++) {
        free(maze[i]);
    }
    free(maze);

    return 0;
}