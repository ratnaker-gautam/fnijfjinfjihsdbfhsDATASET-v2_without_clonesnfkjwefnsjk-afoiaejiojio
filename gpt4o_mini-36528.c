//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define WIDTH 20
#define HEIGHT 20

char maze[HEIGHT][WIDTH];

// Directions for maze generation: right, down, left, up
int dx[] = {1, 0, -1, 0};
int dy[] = {0, 1, 0, -1};

void initializeMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            maze[y][x] = '#'; // Fill maze with walls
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

bool isSafe(int x, int y) {
    return (x > 0 && x < WIDTH - 1 && y > 0 && y < HEIGHT - 1);
}

void carvePath(int x, int y) {
    maze[y][x] = ' '; // Carve a path
    int dir[4] = {0, 1, 2, 3};
    
    // Shuffle directions
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int temp = dir[i];
        dir[i] = dir[j];
        dir[j] = temp;
    }
    
    for (int i = 0; i < 4; i++) {
        int nx = x + dx[dir[i]] * 2; // step size of 2
        int ny = y + dy[dir[i]] * 2;
        if (isSafe(nx, ny) && maze[ny][nx] == '#') {
            maze[y + dy[dir[i]]][x + dx[dir[i]]] = ' '; // Remove wall
            carvePath(nx, ny); // Recursively carve path
        }
    }
}

void generateMaze() {
    srand(time(NULL));
    initializeMaze();
    carvePath(1, 1); // Start carving from initial position
    maze[0][1] = ' '; // Entrance
    maze[HEIGHT - 1][WIDTH - 2] = ' '; // Exit
}

int main() {
    generateMaze();
    printMaze();
    return 0;
}