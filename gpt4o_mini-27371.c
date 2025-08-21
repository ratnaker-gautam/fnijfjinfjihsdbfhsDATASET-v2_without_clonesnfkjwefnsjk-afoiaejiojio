//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    char grid[HEIGHT][WIDTH];
    Point start;
    Point end;
} Maze;

void initializeMaze(Maze *maze) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            maze->grid[y][x] = '#'; // Fill maze with walls
        }
    }
    maze->start.x = 1; maze->start.y = 0;
    maze->end.x = WIDTH - 2; maze->end.y = HEIGHT - 1;
    maze->grid[maze->start.y][maze->start.x] = 'S'; // Start point
    maze->grid[maze->end.y][maze->end.x] = 'E'; // End point
}

void carvePath(Maze *maze, int x, int y) {
    int directions[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}}; // N, S, W, E
    int r = rand() % 4;

    for (int i = 0; i < 4; i++) {
        int newDir = (r + i) % 4;
        int nx = x + directions[newDir][0] * 2;
        int ny = y + directions[newDir][1] * 2;

        if (nx > 0 && ny > 0 && nx < WIDTH - 1 && ny < HEIGHT - 1 && maze->grid[ny][nx] == '#') {
            maze->grid[ny][nx] = ' '; // Carve out space
            maze->grid[y + directions[newDir][1]][x + directions[newDir][0]] = ' '; // Carve connecting path
            carvePath(maze, nx, ny);
        }
    }
}

void generateMaze(Maze *maze) {
    carvePath(maze, maze->start.x, maze->start.y);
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
    srand((unsigned int)time(NULL));
    Maze maze;

    initializeMaze(&maze);
    generateMaze(&maze);
    printMaze(&maze);

    return 0;
}