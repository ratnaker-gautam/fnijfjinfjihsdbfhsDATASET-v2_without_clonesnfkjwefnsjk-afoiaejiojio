//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: secure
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
            maze[i][j] = WALL;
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

int isValid(Point p, char maze[HEIGHT][WIDTH]) {
    if (p.x <= 0 || p.x >= WIDTH - 1 || p.y <= 0 || p.y >= HEIGHT - 1) {
        return 0;
    }
    return maze[p.y][p.x] == WALL;
}

void carvePath(Point current, char maze[HEIGHT][WIDTH]) {
    maze[current.y][current.x] = PATH;

    // Shuffle directions to randomize path carving
    Point directions[4] = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}};
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        Point temp = directions[i];
        directions[i] = directions[j];
        directions[j] = temp;
    }

    for (int i = 0; i < 4; i++) {
        Point next = {current.x + directions[i].x * 2, current.y + directions[i].y * 2};

        if (isValid(next, maze)) {
            maze[current.y + directions[i].y][current.x + directions[i].x] = PATH;
            carvePath(next, maze);
        }
    }
}

void generateMaze(char maze[HEIGHT][WIDTH]) {
    srand(time(NULL));
    Point start = {1, 1};

    carvePath(start, maze);
}

int main() {
    char maze[HEIGHT][WIDTH];
    initializeMaze(maze);
    generateMaze(maze);
    printMaze(maze);
    return 0;
}