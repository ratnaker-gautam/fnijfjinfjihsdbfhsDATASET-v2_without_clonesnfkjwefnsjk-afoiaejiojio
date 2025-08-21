//MISTRAL-7B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 25
#define HEIGHT 25
#define WALL 0
#define PATH 1

int maze[WIDTH][HEIGHT];

void generateMaze(int x, int y) {
    int directions[] = {-2, -2, -2, 0, 0, 2, 2, 2};
    int numDirections = sizeof(directions) / sizeof(int);
    int r;

    maze[x][y] = PATH;

    for (int i = 0; i < numDirections; i++) {
        r = rand() % numDirections;
        int dx = x + directions[i] / 2;
        int dy = y + directions[i] % 2;

        if (isValid(dx, dy)) {
            maze[x + directions[i] / 2][y + directions[i] % 2] = PATH;
            generateMaze(dx, dy);
        }
    }
}

int isValid(int x, int y) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
        return 0;
    }

    if (maze[x][y] == WALL) {
        return 1;
    }

    return 0;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            maze[i][j] = WALL;
        }
    }

    generateMaze(1, 1);

    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (maze[i][j] == WALL) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    return 0;
}