//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    int width;
    int height;
    Point start;
    Point end;
    int walls[100][100];
} Maze;

void generateMaze(Maze *maze) {
    int width = maze->width;
    int height = maze->height;
    Point start = maze->start;
    Point end = maze->end;
    int walls[100][100];

    // Fill walls with 1
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            walls[i][j] = 1;
        }
    }

    // Generate maze using Prim's algorithm
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            if (walls[i][j] == 0 && start.x!= j && start.y!= i) {
                walls[i][j] = 1;
                maze->start.x = j;
                maze->start.y = i;
            }
        }
    }

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            if (walls[i][j] == 0 && end.x!= j && end.y!= i) {
                walls[i][j] = 1;
                maze->end.x = j;
                maze->end.y = i;
            }
        }
    }

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            if (walls[i][j] == 0) {
                Point current = {j, i};
                Point next = {0, 0};
                int pathCost = 0;
                int currentCost = 0;
                int nextCost = 0;
                int dir = 0;

                while (current.x!= end.x || current.y!= end.y) {
                    if (walls[current.y + 1][current.x] == 0) {
                        next.y = current.y + 1;
                        next.x = current.x;
                        nextCost = pathCost + 1;
                        dir = 1;
                    } else if (walls[current.y - 1][current.x] == 0) {
                        next.y = current.y - 1;
                        next.x = current.x;
                        nextCost = pathCost + 1;
                        dir = -1;
                    } else if (walls[current.y][current.x + 1] == 0) {
                        next.y = current.y;
                        next.x = current.x + 1;
                        nextCost = pathCost + 1;
                        dir = 2;
                    } else if (walls[current.y][current.x - 1] == 0) {
                        next.y = current.y;
                        next.x = current.x - 1;
                        nextCost = pathCost + 1;
                        dir = 3;
                    } else {
                        next.y = current.y;
                        next.x = current.x;
                        nextCost = pathCost + 1;
                        dir = 4;
                    }

                    if (nextCost < currentCost) {
                        currentCost = nextCost;
                        current = next;
                    } else if (nextCost == currentCost) {
                        if (dir!= 0) {
                            current = next;
                        }
                    }
                }

                walls[current.y][current.x] = 2;
            }
        }
    }

    // Print maze
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            printf("%d ", walls[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    int width = 10;
    int height = 10;
    int startX = 4;
    int startY = 5;
    int endX = 8;
    int endY = 2;

    Maze maze = {width, height, {startX, startY}, {endX, endY}, {1}};
    generateMaze(&maze);
    return 0;
}