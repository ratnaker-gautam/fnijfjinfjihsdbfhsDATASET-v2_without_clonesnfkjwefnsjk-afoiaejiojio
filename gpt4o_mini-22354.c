//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 15
#define WALL '#'
#define PATH ' '
#define START 'S'
#define END 'E'

typedef struct {
    int x;
    int y;
} Position;

void initializeMaze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            // Fill the maze with walls
            maze[i][j] = WALL;
        }
    }
}

void printMaze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            putchar(maze[i][j]);
        }
        putchar('\n');
    }
}

int isValidMove(char maze[HEIGHT][WIDTH], int x, int y) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) return 0;
    return maze[y][x] == WALL;
}

void carvePath(char maze[HEIGHT][WIDTH], int x, int y) {
    int directions[4][2] = { {0, 1}, {1, 0}, {0, -1}, {-1, 0} };
    int randomDir;
    
    for (int i = 0; i < 4; i++) {
        randomDir = rand() % 4;
        int newX = x + directions[randomDir][0] * 2;
        int newY = y + directions[randomDir][1] * 2;
        
        if (isValidMove(maze, newX, newY)) {
            maze[newY][newX] = PATH; // carve the path
            maze[y + directions[randomDir][1]][x + directions[randomDir][0]] = PATH; // carve the wall between
            carvePath(maze, newX, newY); // recursive carving
        }
    }
}

void generateMaze(char maze[HEIGHT][WIDTH]) {
    srand(time(NULL)); // seed for randomness
    maze[1][1] = PATH; // start at position (1,1)
    carvePath(maze, 1, 1);
    
    maze[1][0] = START; // starting point
    maze[HEIGHT - 2][WIDTH - 1] = END; // exit point
}

void placeStartEnd(char maze[HEIGHT][WIDTH]) {
    maze[1][1] = START;
    maze[HEIGHT - 2][WIDTH - 2] = END;
}

int main() {
    char maze[HEIGHT][WIDTH];
    initializeMaze(maze);
    generateMaze(maze);
    placeStartEnd(maze);

    printf("Generated Maze:\n");
    printMaze(maze);
    return 0;
}