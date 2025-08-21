//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROW 10
#define COL 10

int maze[ROW][COL] = {0};
int start[2] = {0, 0};
int end[2] = {ROW - 1, COL - 1};

void generateMaze() {
    srand(time(NULL));
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            maze[i][j] = rand() % 2;
        }
    }
    maze[start[0]][start[1]] = 0;
    maze[end[0]][end[1]] = 0;
}

void printMaze() {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            if (maze[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int checkBoundary(int x, int y) {
    if (x >= 0 && x < ROW && y >= 0 && y < COL) {
        return 1;
    }
    return 0;
}

int checkExit(int x, int y) {
    if (x == end[0] && y == end[1]) {
        return 1;
    }
    return 0;
}

void findRoute(int x, int y) {
    maze[x][y] = 2;
    if (checkExit(x, y)) {
        printf("Exit found!\n");
        return;
    }
    int directions[4] = {0, 1, 0, -1};
    for (int i = 0; i < 4; i++) {
        if (checkBoundary(x + directions[i], y)) {
            if (maze[x + directions[i]][y] == 0) {
                findRoute(x + directions[i], y);
            }
        }
    }
}

int main() {
    generateMaze();
    printMaze();
    findRoute(start[0], start[1]);
    return 0;
}