//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define WALL '#'
#define PATH ' '

void initializeMaze(char maze[HEIGHT][WIDTH]);
void generateMaze(char maze[HEIGHT][WIDTH], int x, int y);
void printMaze(char maze[HEIGHT][WIDTH]);
int isSafe(int x, int y);

int main() {
    char maze[HEIGHT][WIDTH];
    initializeMaze(maze);
    
    srand(time(0)); // seed for random number generation
    generateMaze(maze, 1, 1); // start generating from (1, 1)

    printMaze(maze);
    return 0;
}

void initializeMaze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            // Set borders as walls
            if (i == 0 || j == 0 || i == HEIGHT - 1 || j == WIDTH - 1) {
                maze[i][j] = WALL;
            } else {
                maze[i][j] = PATH; // initialize inner cells to path
            }
        }
    }
}

void generateMaze(char maze[HEIGHT][WIDTH], int x, int y) {
    int dx[4] = {2, -2, 0, 0}; // x-direction for movements, right, left
    int dy[4] = {0, 0, 2, -2}; // y-direction for movements, down, up

    // Shuffle directions to create a maze path
    for (int i = 0; i < 4; i++) {
        int r = rand() % 4;
        int tempX = dx[i];
        dx[i] = dx[r];
        dx[r] = tempX;
        
        tempX = dy[i];
        dy[i] = dy[r];
        dy[r] = tempX;
    }

    for (int i = 0; i < 4; i++) {
        int newX = x + dx[i];
        int newY = y + dy[i];
        // Check if new cells are within bounds and are a path
        if (isSafe(newX, newY) && maze[newY][newX] == PATH) {
            maze[y + dy[i] / 2][x + dx[i] / 2] = PATH; // remove wall
            maze[newY][newX] = PATH; // create new path
            generateMaze(maze, newX, newY); // recursively generate maze
        }
    }
}

int isSafe(int x, int y) {
    return (x > 0 && x < WIDTH - 1 && y > 0 && y < HEIGHT - 1);
}

void printMaze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(maze[i][j]);
        }
        putchar('\n');
    }
}