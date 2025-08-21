//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

void generateMaze(char maze[ROWS][COLS]);
void printMaze(const char maze[ROWS][COLS]);
int checkExit(int x, int y);
void solveMaze(char maze[ROWS][COLS]);

int main() {
    srand(time(NULL));
    char maze[ROWS][COLS];
    generateMaze(maze);
    printMaze(maze);
    solveMaze(maze);
    return 0;
}

void generateMaze(char maze[ROWS][COLS]) {
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            maze[i][j] = rand() % 2? '.' : '#';
        }
    }
}

void printMaze(const char maze[ROWS][COLS]) {
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int checkExit(int x, int y) {
    return x == COLS - 1 && y == ROWS - 1;
}

void solveMaze(char maze[ROWS][COLS]) {
    int startX = 0, startY = 0;
    while (!checkExit(startX, startY)) {
        int dx = rand() % 3 - 1 + startX;
        int dy = rand() % 3 - 1 + startY;
        if (maze[startY + dy][startX + dx] == '.') {
            maze[startY][startX] = '.';
            maze[startY + dy][startX + dx] = '*';
            startX += dx;
            startY += dy;
        }
    }
    printf("Solution:\n");
    printMaze(maze);
}