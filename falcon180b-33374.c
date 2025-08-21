//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 10
#define WIDTH 10
#define NUM_ROBOTS 10

int grid[HEIGHT][WIDTH];

void initGrid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void printGrid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

void robotMove(int r, int x, int y, int dx, int dy) {
    if (x + dx >= 0 && x + dx < WIDTH && y + dy >= 0 && y + dy < HEIGHT && grid[y + dy][x + dx] == 0) {
        grid[y][x] = 0;
        grid[y + dy][x + dx] = r + 1;
        x += dx;
        y += dy;
    }
}

int main() {
    srand(time(NULL));
    initGrid();
    printGrid();

    int robots[NUM_ROBOTS];
    for (int i = 0; i < NUM_ROBOTS; i++) {
        int x, y;
        do {
            x = rand() % WIDTH;
            y = rand() % HEIGHT;
        } while (grid[y][x]!= 0);
        robots[i] = i + 1;
        grid[y][x] = i + 1;
    }

    for (int i = 0; i < NUM_ROBOTS; i++) {
        int r = robots[i];
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        while (grid[y][x]!= r) {
            x = rand() % WIDTH;
            y = rand() % HEIGHT;
        }
        robotMove(r, x, y, 0, 1);
        robotMove(r, x, y, 0, -1);
        robotMove(r, x, y, 1, 0);
        robotMove(r, x, y, -1, 0);
    }

    printGrid();

    return 0;
}