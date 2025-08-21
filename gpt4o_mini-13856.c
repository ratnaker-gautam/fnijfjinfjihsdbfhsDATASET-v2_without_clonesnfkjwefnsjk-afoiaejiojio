//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

#define PATH ' '
#define WALL '#'

typedef struct {
    int x, y;
} Position;

char maze[HEIGHT][WIDTH];

void initializeMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x % 2 == 0 || y % 2 == 0) {
                maze[y][x] = WALL;  // Create walls
            } else {
                maze[y][x] = PATH;  // Create path
            }
        }
    }
}

void carveMaze(int x, int y) {
    int dir[4] = {0, 1, 2, 3};
    for (int i = 0; i < 4; i++) {
        int r = rand() % 4;
        int temp = dir[i];
        dir[i] = dir[r];
        dir[r] = temp; // Shuffle directions

        int nx = x, ny = y;

        switch (dir[i]) {
            case 0: ny -= 2; break; // Up
            case 1: ny += 2; break; // Down
            case 2: nx -= 2; break; // Left
            case 3: nx += 2; break; // Right
        }

        if (nx > 0 && nx < WIDTH && ny > 0 && ny < HEIGHT && maze[ny][nx] == PATH) {
            maze[ny][nx] = PATH;
            maze[y + (ny - y) / 2][x + (nx - x) / 2] = PATH; // Carve
            carveMaze(nx, ny);
        }
    }
}

void printMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(maze[y][x]);
        }
        putchar('\n');
    }
}

int main() {
    srand(time(NULL));
    initializeMaze();
    carveMaze(1, 1); // Start position
    maze[1][0] = PATH; // Entrance
    maze[HEIGHT-2][WIDTH-1] = PATH; // Exit
    printMaze();
    return 0;
}