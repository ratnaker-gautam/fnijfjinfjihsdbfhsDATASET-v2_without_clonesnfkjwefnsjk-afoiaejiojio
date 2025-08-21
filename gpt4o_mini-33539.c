//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

#define WALL '#'
#define PATH ' '

void initializeMaze(char maze[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x % 2 == 0 || y % 2 == 0) {
                maze[y][x] = WALL;  // set walls
            } else {
                maze[y][x] = PATH;  // set paths
            }
        }
    }
}

void carvePath(char maze[HEIGHT][WIDTH], int x, int y) {
    int dx[] = {2, -2, 0, 0}; // possible moves in x direction
    int dy[] = {0, 0, 2, -2}; // possible moves in y direction
    int directions[] = {0, 1, 2, 3}; // right, left, down, up

    // Shuffle directions to ensure randomness
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int temp = directions[i];
        directions[i] = directions[j];
        directions[j] = temp;
    }

    for (int i = 0; i < 4; i++) {
        int dir = directions[i];
        int newX = x + dx[dir];
        int newY = y + dy[dir];

        if (newX > 0 && newX < WIDTH && newY > 0 && newY < HEIGHT && maze[newY][newX] == PATH) {
            maze[y + dy[dir] / 2][x + dx[dir] / 2] = PATH; // carve path
            carvePath(maze, newX, newY); // recurse
        }
    }
}

void printMaze(char maze[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(maze[y][x]);
        }
        putchar('\n');
    }
}

int main() {
    char maze[HEIGHT][WIDTH];
    srand(time(NULL));

    initializeMaze(maze);
    carvePath(maze, 1, 1);  // Start carving from (1, 1)

    printf("Generated Maze:\n");
    printMaze(maze);

    return 0;
}