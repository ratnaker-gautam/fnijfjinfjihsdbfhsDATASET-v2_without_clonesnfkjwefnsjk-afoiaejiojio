//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define WALL 1
#define PATH 0

int maze[HEIGHT][WIDTH];

void initializeMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i % 2 == 0 || j % 2 == 0) {
                maze[i][j] = WALL; // create walls
            } else {
                maze[i][j] = PATH; // create paths
            }
        }
    }
}

void carvePath(int x, int y) {
    int directions[4][2] = {{2, 0}, {-2, 0}, {0, 2}, {0, -2}}; // right, left, down, up
    int dirIndex, newX, newY;

    // Shuffle directions
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int tempX = directions[i][0];
        int tempY = directions[i][1];
        directions[i][0] = directions[j][0];
        directions[i][1] = directions[j][1];
        directions[j][0] = tempX;
        directions[j][1] = tempY;
    }

    for (int i = 0; i < 4; i++) {
        dirIndex = i;
        newX = x + directions[dirIndex][0];
        newY = y + directions[dirIndex][1];

        if (newX > 0 && newX < WIDTH && newY > 0 && newY < HEIGHT && maze[newY][newX] == PATH) {
            maze[y + directions[dirIndex][1] / 2][x + directions[dirIndex][0] / 2] = PATH; // Remove wall
            carvePath(newX, newY);
        }
    }
}

void generateMaze() {
    srand(time(NULL));
    initializeMaze();
    carvePath(1, 1);
}

void printMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (maze[i][j] == WALL) {
                printf("##");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

int main() {
    generateMaze();
    printMaze();
    return 0;
}