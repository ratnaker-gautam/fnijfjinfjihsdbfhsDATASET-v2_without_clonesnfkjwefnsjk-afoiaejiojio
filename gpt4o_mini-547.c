//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

#define WALL '#'
#define PATH ' '

typedef struct {
    int x, y;
} Point;

void initializeMaze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i % 2 == 0 || j % 2 == 0) {
                maze[i][j] = WALL;
            } else {
                maze[i][j] = PATH;
            }
        }
    }
}

void printMaze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(maze[i][j]);
        }
        putchar('\n');
    }
}

int isValid(int x, int y) {
    return (x > 0 && x < WIDTH - 1 && y > 0 && y < HEIGHT - 1);
}

void carvePath(char maze[HEIGHT][WIDTH], int x, int y) {
    // Array to randomly order directions
    Point directions[4] = { {2, 0}, {0, 2}, {-2, 0}, {0, -2} }; // right, down, left, up
    for (int i = 0; i < 4; i++) {
        int r = rand() % 4;
        Point temp = directions[i];
        directions[i] = directions[r];
        directions[r] = temp;
    }

    for (int i = 0; i < 4; i++) {
        Point dir = directions[i];
        int newX = x + dir.x;
        int newY = y + dir.y;

        if (isValid(newX, newY) && maze[newY][newX] == PATH) {
            maze[y + dir.y / 2][x + dir.x / 2] = PATH; // carve the wall between
            carvePath(maze, newX, newY);
        }
    }
}

void generateMaze(char maze[HEIGHT][WIDTH]) {
    int startX = 1;
    int startY = 1;
    maze[startY][startX] = PATH; // starting point
    carvePath(maze, startX, startY);
}

int main() {
    srand(time(NULL));
    char maze[HEIGHT][WIDTH];
    initializeMaze(maze);
    generateMaze(maze);
    printMaze(maze);
    return 0;
}