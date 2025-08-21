//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    int x;
    int y;
    int w;
    int h;
} Rect;

Point randPoint() {
    Point p;
    p.x = rand() % 10;
    p.y = rand() % 10;
    return p;
}

Rect generateMaze(Rect maze) {
    Point p = randPoint();
    if (p.x < maze.x || p.x >= maze.x + maze.w || p.y < maze.y || p.y >= maze.y + maze.h) {
        return maze;
    }
    maze.w += 1;
    maze.h += 1;
    return generateMaze(maze);
}

void printMaze(Rect maze) {
    for (int y = 0; y < maze.h; y++) {
        for (int x = 0; x < maze.w; x++) {
            if (x % 2 == 0 && y % 2 == 0) {
                printf(" *");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
}

int main() {
    Rect maze;
    maze.x = 0;
    maze.y = 0;
    maze.w = 10;
    maze.h = 10;
    srand(time(0));
    maze = generateMaze(maze);
    printMaze(maze);
    return 0;
}