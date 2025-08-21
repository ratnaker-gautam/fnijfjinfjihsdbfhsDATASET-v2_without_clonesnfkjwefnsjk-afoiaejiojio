//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define ROWS 10
#define COLS 10

void generateMaze(char maze[ROWS][COLS]);
void printMaze(char maze[ROWS][COLS]);
bool checkExit(int x, int y);
void solveMaze(char maze[ROWS][COLS], int startX, int startY);

int main() {
    char maze[ROWS][COLS];
    generateMaze(maze);
    printMaze(maze);
    solveMaze(maze, 0, 0);
    return 0;
}

void generateMaze(char maze[ROWS][COLS]) {
    int x, y;
    for (x = 0; x < ROWS; x++) {
        for (y = 0; y < COLS; y++) {
            maze[x][y] = rand() % 2? '.' : '#';
        }
    }
}

void printMaze(char maze[ROWS][COLS]) {
    int x, y;
    for (x = 0; x < ROWS; x++) {
        for (y = 0; y < COLS; y++) {
            printf("%c", maze[x][y]);
        }
        printf("\n");
    }
}

bool checkExit(int x, int y) {
    if (x == COLS - 1 && y == ROWS - 1) {
        return true;
    }
    return false;
}

void solveMaze(char maze[ROWS][COLS], int startX, int startY) {
    int x, y;
    bool foundExit = false;
    while (!foundExit) {
        for (x = startX; x < COLS; x++) {
            for (y = startY; y < ROWS; y++) {
                if (maze[y][x] == '.' &&!foundExit) {
                    maze[startY][startX] = '.';
                    maze[y][x] = '*';
                    startX = x;
                    startY = y;
                }
            }
        }
        foundExit = checkExit(startX, startY);
    }
}