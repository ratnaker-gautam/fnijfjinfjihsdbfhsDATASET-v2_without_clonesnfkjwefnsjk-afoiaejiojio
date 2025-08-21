//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30

typedef struct {
    int x, y;
} Point;

void generateMaze(char maze[ROWS][COLS]) {
    int startX, startY;
    int endX, endY;

    srand(time(NULL));
    startX = rand() % ROWS;
    startY = rand() % COLS;
    maze[startX][startY] = 'S';

    endX = rand() % ROWS;
    endY = rand() % COLS;
    maze[endX][endY] = 'E';

    int x, y;
    for (y = 0; y < ROWS; y++) {
        for (x = 0; x < COLS; x++) {
            if (maze[y][x]!= 'S' && maze[y][x]!= 'E') {
                maze[y][x] = rand() % 2? '.' : '#';
            }
        }
    }

    int count = 0;
    while (count < 1000) {
        int dx = rand() % 3 - 1;
        int dy = rand() % 3 - 1;

        int nx = startX + dx;
        int ny = startY + dy;

        while (nx >= 0 && nx < ROWS && ny >= 0 && ny < COLS && maze[nx][ny]!= '#') {
            nx += dx;
            ny += dy;
        }

        if (maze[nx][ny] == '#') {
            maze[nx][ny] = '.';
            maze[startX][startY] = '.';
        }

        count++;
    }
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

int main() {
    char maze[ROWS][COLS];
    generateMaze(maze);
    printMaze(maze);

    return 0;
}