//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define W 25
#define H 15
#define X 0
#define Y 0

void initMaze(int maze[H][W]) {
    int i, j;
    for (i = 0; i < H; i++) {
        for (j = 0; j < W; j++) {
            maze[i][j] = 1;
        }
    }
}

void printMaze(int maze[H][W]) {
    int i, j;
    for (i = 0; i < H; i++) {
        for (j = 0; j < W; j++) {
            if (maze[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void generateMaze(int maze[H][W]) {
    int i, j, k, l;
    int count = 0;
    srand(time(NULL));

    initMaze(maze);

    while (count < (W - 1) * (H - 1)) {
        i = rand() % H;
        j = rand() % W;

        if (maze[i][j] == 1 && count % 2 == 0) {
            maze[i][j] = 0;
            count++;
        }
    }

    i = rand() % H;
    j = rand() % W;
    maze[i][j] = 0;
}

int main() {
    int maze[H][W];

    generateMaze(maze);
    printMaze(maze);

    return 0;
}