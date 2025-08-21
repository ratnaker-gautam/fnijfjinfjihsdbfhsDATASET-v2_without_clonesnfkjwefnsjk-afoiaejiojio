//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define WALL '#'
#define PATH ' '
#define START 'S'
#define END 'E'

typedef struct {
    int x, y;
} Position;

void initializeMaze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = WALL;
        }
    }
}

void carvePath(char maze[HEIGHT][WIDTH], Position start) {
    int x = start.x;
    int y = start.y;
    
    // Randomly carve paths in the maze
    int steps = (WIDTH * HEIGHT) / 4;

    for (int i = 0; i < steps; i++) {
        int direction = rand() % 4; // Random direction: 0=up, 1=down, 2=left, 3=right
        switch (direction) {
            case 0: if (y > 1) { maze[--y][x] = PATH; } break; // up
            case 1: if (y < HEIGHT - 2) { maze[++y][x] = PATH; } break; // down
            case 2: if (x > 1) { maze[y][--x] = PATH; } break; // left
            case 3: if (x < WIDTH - 2) { maze[y][++x] = PATH; } break; // right
        }
    }
    
    maze[start.y][start.x] = START;
    maze[y][x] = END; // Place exit at position
}

void printMaze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(maze[i][j]);
        }
        putchar('\n');
    }
}

int main() {
    srand(time(NULL)); // Seed for randomness
    
    char maze[HEIGHT][WIDTH];
    initializeMaze(maze);

    // Set starting point
    Position startPosition = {1, 1}; // Enable paths from a fixed start position
    carvePath(maze, startPosition);
    
    printMaze(maze);
    
    return 0;
}