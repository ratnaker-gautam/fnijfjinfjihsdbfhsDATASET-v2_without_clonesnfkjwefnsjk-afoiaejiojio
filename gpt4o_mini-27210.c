//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define WIDTH 20
#define HEIGHT 20

#define WALL '#'
#define SPACE ' '

typedef struct {
    int x, y;
} Point;

typedef struct {
    char grid[HEIGHT][WIDTH];
} Maze;

void initializeMaze(Maze *maze) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x % 2 == 0 || y % 2 == 0) {
                maze->grid[y][x] = WALL; // Creating walls
            } else {
                maze->grid[y][x] = SPACE; // Open paths
            }
        }
    }
}

void carvePath(Maze *maze, int x, int y) {
    int dx[] = {2, -2, 0, 0};
    int dy[] = {0, 0, 2, -2};

    // Shuffle directions
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int temp = dx[i];
        dx[i] = dx[j];
        dx[j] = temp;
        temp = dy[i];
        dy[i] = dy[j];
        dy[j] = temp;
    }

    for (int i = 0; i < 4; i++) {
        int nx = x + dx[i];
        int ny = y + dy[i];

        if (nx > 0 && nx < WIDTH && ny > 0 && ny < HEIGHT && maze->grid[ny][nx] == SPACE) {
            maze->grid[y + dy[i] / 2][x + dx[i] / 2] = SPACE; // Carve a path
            carvePath(maze, nx, ny); // Recursive call
        }
    }
}

void generateMaze(Maze *maze) {
    srand(time(NULL)); // Seed for randomness
    initializeMaze(maze);
    carvePath(maze, 1, 1); // Start carving from the top-left corner
}

void printMaze(const Maze *maze) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(maze->grid[y][x]);
        }
        putchar('\n');
    }
}

int main() {
    Maze maze;
    generateMaze(&maze);
    printMaze(&maze);

    return 0;
}