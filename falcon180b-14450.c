//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

int maze[HEIGHT][WIDTH];
int startX, startY;
int endX, endY;
int pathX, pathY;
int path[1000];
int pathLength;

void generateMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = 1;
        }
    }
    startX = rand() % HEIGHT;
    startY = rand() % WIDTH;
    maze[startX][startY] = 0;
    endX = rand() % HEIGHT;
    endY = rand() % WIDTH;
    maze[endX][endY] = 0;
}

void printMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (maze[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void findPath() {
    pathLength = 0;
    path[pathLength++] = startX;
    path[pathLength++] = startY;
    while (path[pathLength - 1]!= endX || path[pathLength - 1]!= endY) {
        int dx = rand() % 3 - 1;
        int dy = rand() % 3 - 1;
        while (maze[path[pathLength - 1] + dy][path[pathLength - 1] + dx] == 1) {
            dx = rand() % 3 - 1;
            dy = rand() % 3 - 1;
        }
        path[pathLength++] = path[pathLength - 1] + dy;
        path[pathLength++] = path[pathLength - 1] + dx;
    }
}

void printPath() {
    printf("Path: ");
    for (int i = 0; i < pathLength; i++) {
        printf("%d ", path[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    generateMaze();
    printMaze();
    findPath();
    printPath();
    return 0;
}