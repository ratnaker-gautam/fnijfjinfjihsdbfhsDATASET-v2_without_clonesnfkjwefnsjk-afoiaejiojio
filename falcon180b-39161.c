//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void generateMaze(char maze[10][10], int x, int y) {
    int dir[4][2] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};
    int r = rand() % 4;

    while (maze[y][x] == 0) {
        int nx = x + dir[r][0];
        int ny = y + dir[r][1];

        if (nx >= 0 && nx < 10 && ny >= 0 && ny < 10 && maze[ny][nx] == 0) {
            maze[y][x] = 1;
            maze[ny][nx] = 1;
            x = nx;
            y = ny;
        } else {
            r = (r + 1) % 4;
        }
    }
}

void printMaze(char maze[10][10]) {
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            if (maze[i][j] == 1) {
                printf("  ");
            } else {
                printf("██");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    char maze[10][10];
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            maze[i][j] = 0;
        }
    }

    int startX = 0;
    int startY = 0;

    generateMaze(maze, startX, startY);

    printMaze(maze);

    return 0;
}