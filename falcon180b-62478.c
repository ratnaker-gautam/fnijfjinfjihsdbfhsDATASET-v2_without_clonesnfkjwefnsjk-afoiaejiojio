//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x;
    int y;
} Point;

void generateMaze(char maze[10][10], int startX, int startY) {
    int width = 10;
    int height = 10;
    int numWalls = 0;
    Point current = { startX, startY };

    srand(time(NULL));

    while (numWalls < width * height - 1) {
        int dx = rand() % 3 - 1;
        int dy = rand() % 3 - 1;

        if (dx == 0 && dy == 0)
            continue;

        Point next = { current.x + dx, current.y + dy };

        if (next.x >= 0 && next.x < width && next.y >= 0 && next.y < height && maze[next.x][next.y] == 0) {
            maze[current.x][current.y] = 1;
            maze[next.x][next.y] = 1;
            current = next;
            numWalls++;
        }
    }
}

void printMaze(char maze[10][10]) {
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            if (maze[i][j] == 1)
                printf("  ");
            else
                printf("██");
        }
        printf("\n");
    }
}

int main() {
    char maze[10][10];
    generateMaze(maze, 0, 0);
    printMaze(maze);

    return 0;
}