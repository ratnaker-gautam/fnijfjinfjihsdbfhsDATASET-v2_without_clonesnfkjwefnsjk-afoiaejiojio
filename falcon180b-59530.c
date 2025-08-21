//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

int maze[ROWS][COLS];
int startRow, startCol;
int endRow, endCol;

void generateMaze() {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            maze[i][j] = rand() % 2;
        }
    }
    startRow = rand() % ROWS;
    startCol = rand() % COLS;
    while (maze[startRow][startCol]!= 0) {
        startRow = rand() % ROWS;
        startCol = rand() % COLS;
    }
    endRow = rand() % ROWS;
    endCol = rand() % COLS;
    while (maze[endRow][endCol]!= 0) {
        endRow = rand() % ROWS;
        endCol = rand() % COLS;
    }
    maze[startRow][startCol] = 1;
    maze[endRow][endCol] = 2;
}

void printMaze() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (maze[i][j] == 1) {
                printf("S");
            } else if (maze[i][j] == 2) {
                printf("E");
            } else if (maze[i][j] == 0) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int main() {
    generateMaze();
    printMaze();
    return 0;
}