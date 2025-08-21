//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50

int maze[HEIGHT][WIDTH];
int startX, startY;

void generateMaze(int x, int y) {
    int directions[4][2] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};
    int r = rand() % 4;
    int nx = x + directions[r][0];
    int ny = y + directions[r][1];

    if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT && maze[ny][nx] == 1) {
        maze[ny][nx] = 0;
        generateMaze(nx, ny);
    }
}

void printMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (maze[i][j] == 1)
                printf("#");
            else
                printf(" ");
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = 1;
        }
    }

    generateMaze(0, 0);

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (maze[i][j] == 1) {
                startX = j;
                startY = i;
                maze[i][j] = 2;
            }
        }
    }

    printMaze();

    return 0;
}