//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: funny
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

    // Set start and exit points
    maze[0][0] = '.';
    maze[ROWS - 1][COLS - 1] = 'E';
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
    while (maze[startX][startY]!= '.') {
        startX = rand() % ROWS;
        startY = rand() % COLS;
    }

    maze[startX][startY] = 'S';

    int dx[] = {0, 0, -1, 1};
    int dy[] = {-1, 1, 0, 0};

    int x = startX, y = startY;

    while (!checkExit(x, y)) {
        int dir = rand() % 4;
        x += dx[dir];
        y += dy[dir];

        if (maze[x][y] == '#') {
            x -= dx[dir];
            y -= dy[dir];
        } else {
            maze[x][y] = '.';
        }
    }
}