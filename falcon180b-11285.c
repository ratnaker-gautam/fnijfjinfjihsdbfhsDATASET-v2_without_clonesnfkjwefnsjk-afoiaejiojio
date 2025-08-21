//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

void generateMaze(char maze[ROWS][COLS]);
void printMaze(const char maze[ROWS][COLS]);
int isValid(int x, int y);
int findExit(int x, int y);

int main() {
    srand(time(NULL));
    char maze[ROWS][COLS];

    generateMaze(maze);
    printMaze(maze);

    int playerX = 0;
    int playerY = 0;

    while (!isValid(playerX, playerY)) {
        playerX = rand() % ROWS;
        playerY = rand() % COLS;
    }

    int exitX, exitY;
    exitX = findExit(playerX, playerY);
    exitY = findExit(exitX, playerY);

    printf("Player starts at (%d, %d)\n", playerX, playerY);
    printf("Exit is at (%d, %d)\n", exitX, exitY);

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

int isValid(int x, int y) {
    return x >= 0 && x < ROWS && y >= 0 && y < COLS;
}

int findExit(int x, int y) {
    int dx = 0;
    int dy = 0;

    while (!isValid(x + dx, y + dy)) {
        dx = rand() % 2 - 1;
        dy = rand() % 2 - 1;
    }

    return dx + dy;
}