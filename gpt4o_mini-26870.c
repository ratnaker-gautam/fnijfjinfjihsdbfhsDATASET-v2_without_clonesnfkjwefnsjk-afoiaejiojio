//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAZE_SIZE 21
#define WALL '#'
#define PATH ' '

typedef struct {
    int x;
    int y;
} Point;

void initializeMaze(char maze[MAZE_SIZE][MAZE_SIZE]) {
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            maze[i][j] = WALL;
        }
    }
}

void carvePath(char maze[MAZE_SIZE][MAZE_SIZE], int x, int y) {
    int dirX[] = {2, -2, 0, 0};
    int dirY[] = {0, 0, 2, -2};
    int randomDir, tempX, tempY;

    maze[x][y] = PATH;

    for (int i = 0; i < 4; i++) {
        randomDir = rand() % 4;
        tempX = x + dirX[randomDir];
        tempY = y + dirY[randomDir];

        if (tempX > 0 && tempX < MAZE_SIZE && tempY > 0 && tempY < MAZE_SIZE && maze[tempX][tempY] == WALL) {
            maze[(x + tempX) / 2][(y + tempY) / 2] = PATH; // Create a passage
            carvePath(maze, tempX, tempY);
        }
    }
}

void printMaze(char maze[MAZE_SIZE][MAZE_SIZE]) {
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            putchar(maze[i][j]);
        }
        putchar('\n');
    }
}

int main() {
    srand(time(NULL));
    char maze[MAZE_SIZE][MAZE_SIZE];

    initializeMaze(maze);

    // Start carving from a random position within the maze
    int startX = 1 + (rand() % (MAZE_SIZE - 2)) / 2 * 2; // Ensure odd indices
    int startY = 1 + (rand() % (MAZE_SIZE - 2)) / 2 * 2; // Ensure odd indices

    carvePath(maze, startX, startY);
    maze[startX][startY] = 'S'; // Start point
    maze[MAZE_SIZE-2][MAZE_SIZE-2] = 'E'; // End point

    printf("Generated Maze:\n");
    printMaze(maze);

    return 0;
}