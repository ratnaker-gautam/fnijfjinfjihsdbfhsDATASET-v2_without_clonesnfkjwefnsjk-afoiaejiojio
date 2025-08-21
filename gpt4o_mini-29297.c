//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

typedef enum { WALL, PATH } Cell;

typedef struct {
    Cell grid[HEIGHT][WIDTH];
} Maze;

void initializeMaze(Maze *maze) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x % 2 == 0 || y % 2 == 0) 
                maze->grid[y][x] = WALL;
            else 
                maze->grid[y][x] = PATH;
        }
    }
}

void carvePath(Maze *maze, int x, int y) {
    int direction[4] = {0, 1, 2, 3};
    for (int i = 0; i < 4; i++) {
        int r = rand() % (4 - i);
        int temp = direction[r];
        direction[r] = direction[3 - i];
        direction[3 - i] = temp;
    }

    for (int i = 0; i < 4; i++) {
        int nx = x, ny = y;
        switch (direction[i]) {
            case 0: ny -= 2; break; // Up
            case 1: ny += 2; break; // Down
            case 2: nx -= 2; break; // Left
            case 3: nx += 2; break; // Right
        }
        if (nx > 0 && nx < WIDTH && ny > 0 && ny < HEIGHT && 
            maze->grid[ny][nx] == PATH) {
            maze->grid[y + (ny - y) / 2][x + (nx - x) / 2] = PATH;
            carvePath(maze, nx, ny);
        }
    }
}

void printMaze(const Maze *maze) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (maze->grid[y][x] == WALL) 
                printf("#");
            else 
                printf(" ");
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    Maze maze;
    initializeMaze(&maze);

    carvePath(&maze, 1, 1); // Start carving from (1,1)

    printMaze(&maze); // Display the maze

    return 0;
}