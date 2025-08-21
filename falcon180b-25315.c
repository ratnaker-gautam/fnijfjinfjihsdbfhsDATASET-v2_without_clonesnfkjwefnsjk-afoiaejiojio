//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: active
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
        startX = rand() % ROWS;
        startY = rand() % COLS;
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
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int checkExit(int x, int y) {
    return x == 0 || x == COLS - 1 || y == 0 || y == ROWS - 1;
}

void solveMaze(char maze[ROWS][COLS], int startX, int startY) {
    int dirX[4] = { 0, 1, 0, -1 };
    int dirY[4] = { 1, 0, -1, 0 };
    int nextX, nextY;

    while (1) {
        for (int i = 0; i < 4; i++) {
            nextX = startX + dirX[i];
            nextY = startY + dirY[i];

            if (nextX >= 0 && nextX < COLS && nextY >= 0 && nextY < ROWS && maze[nextY][nextX]!= '#') {
                maze[startY][startX] = '.';
                maze[nextY][nextX] = '.';
                startX = nextX;
                startY = nextY;
                break;
            }
        }

        if (checkExit(startX, startY)) {
            printf("Congratulations! You have reached the exit!\n");
            break;
        }
    }
}