//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

void generateMaze(char maze[ROWS][COLS]);
void printMaze(char maze[ROWS][COLS]);
int checkExit(int x, int y);
void solveMaze(char maze[ROWS][COLS], int startX, int startY);

int main() {
    srand(time(NULL));
    char maze[ROWS][COLS];
    generateMaze(maze);
    printMaze(maze);
    int startX, startY;
    do {
        printf("Enter starting position (row, col): ");
        scanf("%d %d", &startX, &startY);
    } while (!checkExit(startX, startY));
    solveMaze(maze, startX, startY);
    return 0;
}

void generateMaze(char maze[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            maze[i][j] = rand() % 2? '.' : '#';
        }
    }
}

void printMaze(char maze[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

int checkExit(int x, int y) {
    if (x == 0 || x == ROWS - 1 || y == 0 || y == COLS - 1) {
        return 1;
    }
    return 0;
}

void solveMaze(char maze[ROWS][COLS], int startX, int startY) {
    int endX, endY;
    do {
        endX = rand() % ROWS;
        endY = rand() % COLS;
    } while (!checkExit(endX, endY));
    int pathX = startX, pathY = startY;
    while (pathX!= endX || pathY!= endY) {
        int dx = rand() % 2 == 0? -1 : 1;
        int dy = rand() % 2 == 0? -1 : 1;
        while (maze[pathX + dx][pathY + dy] == '#') {
            dx = rand() % 2 == 0? -1 : 1;
            dy = rand() % 2 == 0? -1 : 1;
        }
        maze[pathX][pathY] = '.';
        pathX += dx;
        pathY += dy;
    }
    printf("Solved maze:\n");
    printMaze(maze);
}