//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DELAY 100000
#define DEBUG 0

char maze[ROWS][COLS];
int startRow, startCol;
int endRow, endCol;
int currRow, currCol;
int dir;

void initMaze() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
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
    currRow = startRow;
    currCol = startCol;
    dir = rand() % 4;
}

void printMaze() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (maze[i][j] == 0) {
                printf("  ");
            } else {
                printf("# ");
            }
        }
        printf("\n");
    }
}

void moveRobot() {
    int nRow, nCol;
    nRow = currRow + (dir == 0? -1 : dir == 1? 1 : 0);
    nCol = currCol + (dir == 2? -1 : dir == 3? 1 : 0);
    if (maze[nRow][nCol] == 0) {
        currRow = nRow;
        currCol = nCol;
    }
}

int main() {
    srand(time(NULL));
    initMaze();
    printMaze();
    while (currRow!= endRow || currCol!= endCol) {
        moveRobot();
        printMaze();
        usleep(DELAY);
    }
    printf("Congratulations, Sherlock! You've reached the end of the maze.\n");
    return 0;
}