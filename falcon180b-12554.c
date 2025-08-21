//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 50
#define MAX_COLS 50

void generateMaze(int maze[MAX_ROWS][MAX_COLS], int startRow, int startCol)
{
    int row, col;
    for (row = 0; row < MAX_ROWS; row++) {
        for (col = 0; col < MAX_COLS; col++) {
            maze[row][col] = 1;
        }
    }

    maze[startRow][startCol] = 0;

    int randomRow, randomCol;
    srand(time(NULL));
    while (1) {
        randomRow = rand() % MAX_ROWS;
        randomCol = rand() % MAX_COLS;
        if (maze[randomRow][randomCol] == 1) {
            maze[randomRow][randomCol] = 0;
            if (randomRow > 0 && maze[randomRow - 1][randomCol] == 1) {
                maze[randomRow - 1][randomCol] = 0;
            }
            if (randomRow < MAX_ROWS - 1 && maze[randomRow + 1][randomCol] == 1) {
                maze[randomRow + 1][randomCol] = 0;
            }
            if (randomCol > 0 && maze[randomRow][randomCol - 1] == 1) {
                maze[randomRow][randomCol - 1] = 0;
            }
            if (randomCol < MAX_COLS - 1 && maze[randomRow][randomCol + 1] == 1) {
                maze[randomRow][randomCol + 1] = 0;
            }
        }
    }
}

void printMaze(int maze[MAX_ROWS][MAX_COLS])
{
    int row, col;
    for (row = 0; row < MAX_ROWS; row++) {
        for (col = 0; col < MAX_COLS; col++) {
            if (maze[row][col] == 1) {
                printf("X ");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

int main()
{
    int maze[MAX_ROWS][MAX_COLS];
    generateMaze(maze, 0, 0);
    printMaze(maze);

    return 0;
}