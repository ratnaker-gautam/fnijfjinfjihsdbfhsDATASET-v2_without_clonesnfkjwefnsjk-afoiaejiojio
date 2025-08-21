//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

#define WALL '#'
#define PATH ' '

typedef struct {
    int x, y;
} Position;

void initializeMaze(char maze[HEIGHT][WIDTH]);
void generateMaze(char maze[HEIGHT][WIDTH], int x, int y);
void printMaze(char maze[HEIGHT][WIDTH]);
int isSafe(char maze[HEIGHT][WIDTH], int x, int y);
void shuffleDirections(Position directions[4]);

int main() {
    char maze[HEIGHT][WIDTH];
    srand(time(NULL));

    initializeMaze(maze);
    generateMaze(maze, 1, 1); // Start generating the maze from (1, 1)

    printMaze(maze);
    
    return 0;
}

void initializeMaze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = WALL;
        }
    }
}

void generateMaze(char maze[HEIGHT][WIDTH], int x, int y) {
    Position directions[4] = {
        { 0, 2 }, // Right
        { 2, 0 }, // Down
        { 0, -2 }, // Left
        { -2, 0 }  // Up
    };
    shuffleDirections(directions); // Shuffle directions

    for (int i = 0; i < 4; i++) {
        int newX = x + directions[i].x;
        int newY = y + directions[i].y;

        if (isSafe(maze, newX, newY)) {
            maze[newY][newX] = PATH; // Mark the path
            maze[y + directions[i].y / 2][x + directions[i].x / 2] = PATH;  // Remove wall in between
            generateMaze(maze, newX, newY); // Recursively generate
        }
    }
}

int isSafe(char maze[HEIGHT][WIDTH], int x, int y) {
    return (x > 0 && x < WIDTH && y > 0 && y < HEIGHT && maze[y][x] == WALL);
}

void shuffleDirections(Position directions[4]) {
    for (int i = 0; i < 4; i++) {
        int r = rand() % 4;
        Position temp = directions[i];
        directions[i] = directions[r];
        directions[r] = temp;
    }
}

void printMaze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(maze[i][j]); // Print each character in the maze
        }
        putchar('\n'); // New line after each row
    }
}