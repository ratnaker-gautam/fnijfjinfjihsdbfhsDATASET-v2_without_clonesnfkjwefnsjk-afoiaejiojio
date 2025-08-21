//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

#define WALL '█'
#define PATH ' '

char maze[HEIGHT][WIDTH];

void initializeMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x % 2 == 0 || y % 2 == 0)
                maze[y][x] = WALL;
            else
                maze[y][x] = PATH;
        }
    }
}

void carvePassages(int x, int y) {
    int dir[4] = {0, 1, 2, 3}; // Directions: Up, Down, Left, Right
    // Shuffle the directions
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int temp = dir[i];
        dir[i] = dir[j];
        dir[j] = temp;
    }

    for (int d = 0; d < 4; d++) {
        int nx = x, ny = y;

        switch (dir[d]) {
            case 0: ny -= 2; break; // Up
            case 1: ny += 2; break; // Down
            case 2: nx -= 2; break; // Left
            case 3: nx += 2; break; // Right
        }

        // Check bounds
        if (nx > 0 && nx < WIDTH && ny > 0 && ny < HEIGHT && maze[ny][nx] == PATH) {
            maze[y + (ny - y) / 2][x + (nx - x) / 2] = PATH; // Carve the wall
            maze[ny][nx] = PATH; // Mark the new cell as part of the path
            carvePassages(nx, ny); // Recur for the next cell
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
    carvePassages(1, 1); // Start carving from (1, 1)
    maze[1][0] = PATH; // Start point
    maze[HEIGHT - 2][WIDTH - 1] = PATH; // End point

    printMaze();

    return 0;
}