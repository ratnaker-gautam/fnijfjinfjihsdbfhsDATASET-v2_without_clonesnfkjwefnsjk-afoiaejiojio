//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: energetic
#include <stdio.h>
#include <stdlib.h>

#define N 5 // Size of the maze
#define PATH ' ' // Path in the maze
#define WALL '#' // Wall in the maze
#define VISITED '.' // Visited path

// Function prototypes
void printMaze(char maze[N][N]);
int isPath(char maze[N][N], int x, int y);
int findRoute(char maze[N][N], int x, int y, int endX, int endY);

int main() {
    char maze[N][N] = {
        {'#', '#', '#', '#', '#'},
        {'#', ' ', ' ', '#', '#'},
        {'#', ' ', '#', ' ', '#'},
        {'#', ' ', ' ', ' ', '#'},
        {'#', '#', '#', '#', '#'}
    };

    int startX = 1, startY = 1; // Starting point
    int endX = 3, endY = 3; // Endpoint

    printf("Welcome to the Maze Route Finder! 🌟\n");
    printf("Here’s the maze we are going to solve!\n");

    printMaze(maze);

    printf("Starting at (%d, %d) and trying to reach (%d, %d)...\n", startX, startY, endX, endY);

    if (findRoute(maze, startX, startY, endX, endY)) {
        printf("Yay! We found a route!! 🎉\n");
        printMaze(maze);
    } else {
        printf("Oops! No route found! 🔴\n");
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

// Function to check if a position is valid for the path
int isPath(char maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && (maze[x][y] == PATH || maze[x][y] == ' '));
}

// Function to find the route using Depth-First Search
int findRoute(char maze[N][N], int x, int y, int endX, int endY) {
    // Check if we reached the end
    if (x == endX && y == endY) {
        maze[x][y] = VISITED; // Mark the endpoint
        return 1; // Success!
    }

    // Check for valid moves
    if (isPath(maze, x, y)) {
        maze[x][y] = VISITED; // Mark as visited

        // Moving in all four directions (up, down, left, right)
        if (findRoute(maze, x - 1, y, endX, endY) ||  // Up
            findRoute(maze, x + 1, y, endX, endY) ||  // Down
            findRoute(maze, x, y - 1, endX, endY) ||  // Left
            findRoute(maze, x, y + 1, endX, endY)) {  // Right
            return 1; // If any direction leads to the end, we found a route!
        }

        maze[x][y] = PATH; // Mark as unvisited if no route found from here
    }

    return 0; // No route found from this position
}