//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <limits.h>

#define SIZE 100
#define WALL '#'
#define PATH '.'
#define START 'S'
#define END 'E'

int maze[SIZE][SIZE];
int startX, startY, endX, endY;

void initMaze() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            maze[i][j] = WALL;
        }
    }
    startX = rand() % SIZE;
    startY = rand() % SIZE;
    endX = rand() % SIZE;
    endY = rand() % SIZE;
    maze[startX][startY] = START;
    maze[endX][endY] = END;
    for (int i = 0; i < SIZE; i++) {
        if (i!= startX && i!= endX) {
            maze[i][startY] = PATH;
        }
    }
    for (int j = 0; j < SIZE; j++) {
        if (j!= startY && j!= endY) {
            maze[startX][j] = PATH;
        }
    }
}

void printMaze() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int findPath(int x, int y) {
    if (x == endX && y == endY) {
        return 0;
    }
    int path = 0;
    if (maze[x][y] == PATH && y > startY) {
        path = findPath(x, y - 1);
    }
    if (maze[x][y] == PATH && x < endX) {
        path = findPath(x + 1, y);
    }
    if (maze[x][y] == PATH && x > startX) {
        path = findPath(x - 1, y);
    }
    if (maze[x][y] == PATH && y < endY) {
        path = findPath(x, y + 1);
    }
    return path;
}

int main() {
    srand(time(NULL));
    initMaze();
    printMaze();
    int path = findPath(startX, startY);
    if (path == 0) {
        printf("Path found!\n");
    } else {
        printf("No path found.\n");
    }
    return 0;
}