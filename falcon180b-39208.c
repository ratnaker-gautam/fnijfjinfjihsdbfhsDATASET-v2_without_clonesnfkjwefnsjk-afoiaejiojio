//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: happy
#include <stdio.h>
#include <stdlib.h>

#define ROWS 10
#define COLS 10

void createMaze(char maze[ROWS][COLS]);
void printMaze(char maze[ROWS][COLS]);
void findRoute(char maze[ROWS][COLS], int startRow, int startCol, int endRow, int endCol);

int main() {
    char maze[ROWS][COLS];
    createMaze(maze);
    printMaze(maze);
    findRoute(maze, 0, 0, ROWS - 1, COLS - 1);
    return 0;
}

void createMaze(char maze[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            maze[i][j] = rand() % 2? '.' : '#';
        }
    }
}

void printMaze(char maze[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

void findRoute(char maze[ROWS][COLS], int startRow, int startCol, int endRow, int endCol) {
    int row = startRow, col = startCol;
    int dir = 0;
    while (row!= endRow || col!= endCol) {
        if (maze[row][col] == '.') {
            switch (dir) {
                case 0:
                    if (col > 0 && maze[row][col - 1] == '.') {
                        row += 1;
                        col -= 1;
                    }
                    break;
                case 1:
                    if (row > 0 && maze[row - 1][col] == '.') {
                        row -= 1;
                        col += 1;
                    }
                    break;
                case 2:
                    if (col < COLS - 1 && maze[row][col + 1] == '.') {
                        row += 1;
                        col += 1;
                    }
                    break;
                case 3:
                    if (row < ROWS - 1 && maze[row + 1][col] == '.') {
                        row += 1;
                        col -= 1;
                    }
                    break;
            }
        }
        else {
            dir = (dir + 1) % 4;
        }
    }
    printf("Route found from (%d,%d) to (%d,%d)\n", startRow, startCol, endRow, endCol);
}