//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 11

char maze[HEIGHT][WIDTH];
int startX, startY, endX, endY;

void generateMaze() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            maze[i][j] = rand() % 2 == 0? '.' : '#';
        }
    }
    startX = rand() % WIDTH;
    startY = rand() % HEIGHT;
    endX = rand() % WIDTH;
    endY = rand() % HEIGHT;
    maze[startY][startX] = 'S';
    maze[endY][endX] = 'E';
}

void printMaze() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

int isValid(int x, int y) {
    return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT;
}

void solveMaze(int x, int y) {
    if (x == endX && y == endY) {
        return;
    }
    if (!isValid(x, y)) {
        return;
    }
    if (maze[y][x] == '#') {
        return;
    }
    maze[y][x] = '.';
    solveMaze(x - 1, y);
    solveMaze(x + 1, y);
    solveMaze(x, y - 1);
    solveMaze(x, y + 1);
}

int main() {
    srand(time(NULL));
    generateMaze();
    printMaze();
    solveMaze(startX, startY);
    printMaze();
    return 0;
}