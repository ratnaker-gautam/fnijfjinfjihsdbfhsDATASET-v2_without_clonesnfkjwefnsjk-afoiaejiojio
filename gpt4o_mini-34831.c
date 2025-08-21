//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define PATH ' '
#define WALL '#'

void initializeMaze(char maze[HEIGHT][WIDTH]);
void generateMaze(char maze[HEIGHT][WIDTH], int x, int y);
void printMaze(char maze[HEIGHT][WIDTH]);
int isValid(int x, int y, char maze[HEIGHT][WIDTH]);

int main() {
    char maze[HEIGHT][WIDTH];
    srand(time(NULL)); // Seed the random number generator
    
    initializeMaze(maze);
    generateMaze(maze, 1, 1);
    printMaze(maze);
    
    return 0;
}

void initializeMaze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = WALL; // Start with all walls
        }
    }
    // Create entrance and exit
    maze[1][0] = PATH; // Entrance
    maze[HEIGHT - 2][WIDTH - 1] = PATH; // Exit
}

void generateMaze(char maze[HEIGHT][WIDTH], int x, int y) {
    // Direction vectors: right, down, left, up
    int dir[4][2] = {{0, 2}, {2, 0}, {0, -2}, {-2, 0}};
    // Shuffle directions
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int temp0 = dir[i][0], temp1 = dir[i][1];
        dir[i][0] = dir[j][0];
        dir[i][1] = dir[j][1];
        dir[j][0] = temp0;
        dir[j][1] = temp1;
    }

    for (int i = 0; i < 4; i++) {
        int newX = x + dir[i][0];
        int newY = y + dir[i][1];
        if (isValid(newX, newY, maze)) {
            maze[newY][newX] = PATH; // Carve a path to the new location
            maze[y + dir[i][1] / 2][x + dir[i][0] / 2] = PATH; // Carve the wall between
            generateMaze(maze, newX, newY); // Recur
        }
    }
}

int isValid(int x, int y, char maze[HEIGHT][WIDTH]) {
    return x > 0 && x < WIDTH && y > 0 && y < HEIGHT && maze[y][x] == WALL;
}

void printMaze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(maze[i][j]);
        }
        putchar('\n');
    }
}