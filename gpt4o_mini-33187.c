//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

char maze[HEIGHT][WIDTH];

void initializeMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            maze[y][x] = '#';  // Wall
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

void carvePath(int x, int y) {
    int dir[4][2] = { { 0, 2 }, { 2, 0 }, { 0, -2 }, { -2, 0 } }; // Right, Down, Left, Up
    shuffleDirections(dir); // Shuffle directions for randomness

    for (int i = 0; i < 4; i++) {
        int nx = x + dir[i][0];
        int ny = y + dir[i][1];
        
        if (nx > 0 && ny > 0 && nx < WIDTH && ny < HEIGHT && maze[ny][nx] == '#') {
            maze[ny][nx] = ' ';  // Carve out the path
            maze[y + dir[i][1] / 2][x + dir[i][0] / 2] = ' ';  // Make a path between the cells
            carvePath(nx, ny); // Recur for next cell
        }
    }
}

void shuffleDirections(int dir[4][2]) {
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int tempX = dir[i][0], tempY = dir[i][1];
        dir[i][0] = dir[j][0];
        dir[i][1] = dir[j][1];
        dir[j][0] = tempX;
        dir[j][1] = tempY;
    }
}

int main() {
    srand(time(NULL));
    initializeMaze();
    
    maze[1][1] = ' '; // Start point
    carvePath(1, 1); // Start carving from this point

    printf("Maze Generated:\n");
    printMaze();

    return 0;
}