//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 10

// Function prototypes
void printMaze(char maze[N][N]);
bool findRoute(char maze[N][N], int x, int y, int endX, int endY);
bool isSafe(char maze[N][N], int x, int y);

// The maze represented as a 2D array
char maze[N][N] = {
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
    {'#', ' ', ' ', '#', ' ', ' ', ' ', '#', 'E', '#'},
    {'#', ' ', '#', '#', ' ', '#', ' ', ' ', ' ', '#'},
    {'#', ' ', ' ', ' ', ' ', '#', '#', '#', ' ', '#'},
    {'#', '#', '#', '#', ' ', ' ', ' ', '#', ' ', '#'},
    {'#', 'S', ' ', '#', '#', '#', ' ', '#', ' ', '#'},
    {'#', '#', ' ', ' ', ' ', '#', ' ', ' ', ' ', '#'},
    {'#', ' ', '#', '#', '#', '#', '#', '#', ' ', '#'},
    {'#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
};

// Start and End points
int startX = 5, startY = 1; // 'S'
int endX = 1, endY = 8;     // 'E'

int main() {
    printf("Welcome to the Maze Route Finder!\n");
    printf("Find your way from 'S' (Start) to 'E' (End).\n");
    
    printMaze(maze);
    
    if (findRoute(maze, startX, startY, endX, endY)) {
        printf("Path found!\n");
    } else {
        printf("No path found!\n");
    }

    return 0;
}

// Function to print the maze
void printMaze(char maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

// Function to check if the cell can be visited
bool isSafe(char maze[N][N], int x, int y) {
    // Check boundaries and if the cell is not a wall
    return (x >= 0 && x < N && y >= 0 && y < N && (maze[x][y] == ' ' || maze[x][y] == 'E'));
}

// Recursive function to find the route
bool findRoute(char maze[N][N], int x, int y, int endX, int endY) {
    // Check if we reached the destination
    if (x == endX && y == endY) {
        maze[x][y] = '*'; // Mark the end point
        printMaze(maze);
        return true;
    }

    // Check if current cell is safe
    if (isSafe(maze, x, y)) {
        // Mark the current cell as part of the path
        maze[x][y] = '*';

        // Move in all four possible directions
        if (findRoute(maze, x + 1, y, endX, endY)) return true; // Down
        if (findRoute(maze, x - 1, y, endX, endY)) return true; // Up
        if (findRoute(maze, x, y + 1, endX, endY)) return true; // Right
        if (findRoute(maze, x, y - 1, endX, endY)) return true; // Left

        // Backtrack if none of the directions worked
        maze[x][y] = ' ';
    }

    return false; // Return false if no route found
}