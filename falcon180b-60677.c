//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define WALL '#'
#define PATH''
#define START 'S'
#define END 'E'

void generateMaze(char maze[ROWS][COLS]);
void printMaze(char maze[ROWS][COLS]);
int isValid(int x, int y);

int main() {
    srand(time(NULL));
    char maze[ROWS][COLS] = { { WALL } };
    generateMaze(maze);
    printMaze(maze);
    return 0;
}

void generateMaze(char maze[ROWS][COLS]) {
    int startX, startY;
    int endX, endY;
    int x, y;

    startX = rand() % ROWS;
    startY = rand() % COLS;
    maze[startX][startY] = START;

    endX = rand() % ROWS;
    endY = rand() % COLS;
    maze[endX][endY] = END;

    dfs(maze, startX, startY);
}

void dfs(char maze[ROWS][COLS], int x, int y) {
    int dir[4][2] = {{ 0, 1 }, { 0, -1 }, { 1, 0 }, { -1, 0 }};
    int i, nx, ny;

    for (i = 0; i < 4; i++) {
        nx = x + dir[i][0];
        ny = y + dir[i][1];

        if (isValid(nx, ny) && maze[nx][ny] == WALL) {
            maze[x][y] |= dir[i][0] << 1;
            maze[nx][ny] |= dir[i][1] << 1;
            dfs(maze, nx, ny);
        }
    }
}

int isValid(int x, int y) {
    return x >= 0 && x < ROWS && y >= 0 && y < COLS;
}

void printMaze(char maze[ROWS][COLS]) {
    int i, j;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}