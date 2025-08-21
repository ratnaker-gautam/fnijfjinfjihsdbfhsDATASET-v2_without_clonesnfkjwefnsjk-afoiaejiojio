//Code Llama-13B DATASET v1.0 Category: Procedurally Generated Maze ; Style: curious
/*
 * Curious Procedurally Generated Maze Example Program
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10

// Maze cell types
#define WALL 1
#define FLOOR 0

// Maze generation functions
void generateMaze(int maze[MAP_WIDTH][MAP_HEIGHT]);
void printMaze(int maze[MAP_WIDTH][MAP_HEIGHT]);

int main() {
    int maze[MAP_WIDTH][MAP_HEIGHT];
    generateMaze(maze);
    printMaze(maze);
    return 0;
}

void generateMaze(int maze[MAP_WIDTH][MAP_HEIGHT]) {
    // Initialize maze
    for (int i = 0; i < MAP_WIDTH; i++) {
        for (int j = 0; j < MAP_HEIGHT; j++) {
            maze[i][j] = FLOOR;
        }
    }

    // Set random starting point
    int startX = rand() % MAP_WIDTH;
    int startY = rand() % MAP_HEIGHT;
    maze[startX][startY] = WALL;

    // Generate maze using recursive backtracking
    generateMazeRecursive(maze, startX, startY);
}

void generateMazeRecursive(int maze[MAP_WIDTH][MAP_HEIGHT], int x, int y) {
    // Base case: if the current cell is the goal, return
    if (x == MAP_WIDTH - 1 && y == MAP_HEIGHT - 1) {
        return;
    }

    // Mark current cell as visited
    maze[x][y] = WALL;

    // Generate random directions
    int dirX = rand() % 2 - 1;
    int dirY = rand() % 2 - 1;

    // Check if new cell is within bounds
    int newX = x + dirX;
    int newY = y + dirY;
    if (newX < 0 || newX >= MAP_WIDTH || newY < 0 || newY >= MAP_HEIGHT) {
        return;
    }

    // Check if new cell is not a wall
    if (maze[newX][newY] == WALL) {
        return;
    }

    // Recursively generate maze in new cell
    generateMazeRecursive(maze, newX, newY);
}

void printMaze(int maze[MAP_WIDTH][MAP_HEIGHT]) {
    for (int i = 0; i < MAP_WIDTH; i++) {
        for (int j = 0; j < MAP_HEIGHT; j++) {
            if (maze[i][j] == WALL) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}