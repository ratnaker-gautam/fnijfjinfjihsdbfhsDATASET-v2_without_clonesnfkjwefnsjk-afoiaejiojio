//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define WIDTH 20
#define HEIGHT 20
#define MARGIN 1

int main() {
    int maze[HEIGHT][WIDTH];
    int x, y, dir, nx, ny, dx, dy, i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            maze[i][j] = 0;
        }
    }

    srand(time(NULL));
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (rand() % 2 == 0) {
                x = rand() % (WIDTH - 1);
                y = rand() % (HEIGHT - 1);
                dir = rand() % 4;
                maze[i][j] = dir;
            }
        }
    }

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (maze[i][j] == 1) {
                for (dx = -1; dx <= 1; dx++) {
                    for (dy = -1; dy <= 1; dy++) {
                        if (dx == 0 && dy == 0) continue;
                        nx = j + dx;
                        ny = i + dy;
                        if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT && maze[ny][nx] == 0) {
                            maze[ny][nx] = maze[i][j] + 1;
                        }
                    }
                }
            }
        }
    }

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (maze[i][j] == 0) {
                maze[i][j] = 2;
            } else if (maze[i][j] == 1) {
                maze[i][j] = 3;
            }
        }
    }

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (maze[i][j] == 3) {
                printf(" ");
            } else if (maze[i][j] == 2) {
                printf("#");
            } else {
                printf("*");
            }
        }
        printf("\n");
    }

    return 0;
}