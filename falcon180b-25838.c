//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

int maze[ROWS][COLS] = {
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
    {0, 1, 0, 0, 0, 0, 0, 0, 1, 0},
    {0, 1, 1, 0, 0, 0, 0, 0, 1, 0},
    {0, 1, 1, 1, 0, 0, 0, 0, 1, 0},
    {0, 1, 1, 1, 1, 0, 0, 0, 1, 0},
    {0, 1, 1, 1, 1, 1, 0, 0, 1, 0},
    {0, 1, 1, 1, 1, 1, 1, 0, 1, 0},
    {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
};

void printMaze(int maze[ROWS][COLS]) {
    int i, j;
    for(i = 0; i < ROWS; i++) {
        for(j = 0; j < COLS; j++) {
            if(maze[i][j] == 1)
                printf("  ");
            else
                printf("██");
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    int startRow = rand() % ROWS;
    int startCol = rand() % COLS;
    int endRow = rand() % ROWS;
    int endCol = rand() % COLS;

    while(startRow == endRow && startCol == endCol) {
        startRow = rand() % ROWS;
        startCol = rand() % COLS;
        endRow = rand() % ROWS;
        endCol = rand() % COLS;
    }

    maze[startRow][startCol] = 2;
    maze[endRow][endCol] = 3;

    printMaze(maze);

    return 0;
}