//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH  20
#define HEIGHT 10

#define WALL '#'
#define PATH ' '

char maze[HEIGHT][WIDTH];

void initializeMaze() {
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            maze[i][j] = WALL;
        }
    }
}

void printMaze() {
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            putchar(maze[i][j]);
        }
        putchar('\n');
    }
}

void carvePath(int x, int y) {
    // Randomly choose directions
    int direction[4][2] = {
        {1, 0},  // Down
        {-1, 0}, // Up
        {0, 1},  // Right
        {0, -1}  // Left
    };

    // Shuffle direction array
    for(int i = 0; i < 4; i++) {
        int r = rand() % 4;
        int temp[2] = {direction[i][0], direction[i][1]};
        direction[i][0] = direction[r][0];
        direction[i][1] = direction[r][1];
        direction[r][0] = temp[0];
        direction[r][1] = temp[1];
    }

    for(int i = 0; i < 4; i++) {
        int dx = direction[i][0];
        int dy = direction[i][1];
        int nx = x + dx * 2;
        int ny = y + dy * 2;

        if(nx > 0 && nx < WIDTH - 1 && ny > 0 && ny < HEIGHT - 1 && maze[ny][nx] == WALL) {
            maze[ny][nx] = PATH; // Carve path
            maze[y + dy][x + dx] = PATH; // Carve path to next
            carvePath(nx, ny); // Recurse
        }
    }
}

void generateMaze() {
    initializeMaze();
    srand(time(NULL)); // Random seed
    maze[1][1] = PATH;  // Start point
    carvePath(1, 1); // Start carving path from (1, 1)
}

int main() {
    generateMaze();
    printMaze();
    return 0;
}