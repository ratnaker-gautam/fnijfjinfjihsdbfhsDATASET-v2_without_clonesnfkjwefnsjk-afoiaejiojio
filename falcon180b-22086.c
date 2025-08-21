//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10
#define WALL '#'
#define PATH''
#define START 'S'
#define END 'E'
#define VISITED 'V'

void initMaze(char maze[ROWS][COLS]);
void printMaze(const char maze[ROWS][COLS]);
void solveMaze(char maze[ROWS][COLS]);

int main() {
    srand(time(NULL));
    char maze[ROWS][COLS];
    initMaze(maze);
    printMaze(maze);
    solveMaze(maze);
    return 0;
}

void initMaze(char maze[ROWS][COLS]) {
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            maze[i][j] = WALL;
        }
    }
    maze[0][0] = START;
    maze[ROWS - 1][COLS - 1] = END;
}

void printMaze(const char maze[ROWS][COLS]) {
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

void solveMaze(char maze[ROWS][COLS]) {
    int startRow = 0, startCol = 0;
    while (maze[startRow][startCol]!= START) {
        startRow = rand() % ROWS;
        startCol = rand() % COLS;
    }
    dfs(maze, startRow, startCol);
}

void dfs(char maze[ROWS][COLS], int row, int col) {
    if (row < 0 || row >= ROWS || col < 0 || col >= COLS || maze[row][col] == WALL) {
        return;
    }
    if (maze[row][col] == END) {
        return;
    }
    if (maze[row][col] == VISITED) {
        return;
    }
    maze[row][col] = VISITED;
    dfs(maze, row - 1, col);
    dfs(maze, row + 1, col);
    dfs(maze, row, col - 1);
    dfs(maze, row, col + 1);
}