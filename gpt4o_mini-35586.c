//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

#define MAZE_SIZE 10

// Define the structure to represent coordinates
typedef struct {
    int x, y;
} Coordinate;

// Function to display the maze
void displayMaze(char maze[MAZE_SIZE][MAZE_SIZE]) {
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

// Check if the current position is valid
int isValidMove(char maze[MAZE_SIZE][MAZE_SIZE], int x, int y) {
    return (x >= 0 && x < MAZE_SIZE && y >= 0 && y < MAZE_SIZE && maze[x][y] == '0');
}

// Recursive function to find the route
int findRoute(char maze[MAZE_SIZE][MAZE_SIZE], int x, int y, Coordinate *path, int step) {
    // Check destination
    if (x == MAZE_SIZE - 1 && y == MAZE_SIZE - 1) {
        path[step].x = x;
        path[step].y = y;
        return 1; // Found the route
    }

    // Checking the validity of the current move
    if (isValidMove(maze, x, y)) {
        maze[x][y] = 'X'; // Mark the path

        // Store current position in path
        path[step].x = x;
        path[step].y = y;

        // Recursive exploration in all four directions
        if (findRoute(maze, x + 1, y, path, step + 1) ||
            findRoute(maze, x - 1, y, path, step + 1) ||
            findRoute(maze, x, y + 1, path, step + 1) ||
            findRoute(maze, x, y - 1, path, step + 1)) {
            return 1; // Route found
        }

        // Backtracking
        maze[x][y] = '0'; // Unmark the path
    }

    return 0; // No route found
}

int main() {
    // Initialize a maze
    char maze[MAZE_SIZE][MAZE_SIZE] = {
        {'0', '1', '0', '0', '0', '0', '1', '1', '1', '0'},
        {'0', '1', '0', '1', '1', '0', '0', '0', '1', '0'},
        {'0', '0', '0', '0', '1', '0', '1', '1', '1', '0'},
        {'1', '1', '1', '0', '1', '0', '0', '0', '0', '0'},
        {'0', '0', '0', '0', '1', '1', '1', '1', '1', '1'},
        {'1', '1', '1', '0', '0', '0', '0', '0', '0', '0'},
        {'0', '0', '0', '1', '1', '1', '1', '1', '1', '0'},
        {'0', '1', '0', '0', '0', '0', '0', '0', '0', '0'},
        {'0', '1', '1', '1', '1', '1', '1', '1', '1', '0'},
        {'0', '0', '0', '0', '0', '0', '0', '1', '1', '0'}
    };

    // Create an array to store the path
    Coordinate path[MAZE_SIZE * MAZE_SIZE];
    
    // Display the initial maze
    printf("Initial Maze:\n");
    displayMaze(maze);

    // Find the route
    if (findRoute(maze, 0, 0, path, 0)) {
        printf("Route found:\n");
        for (int i = 0; i < MAZE_SIZE * MAZE_SIZE; i++) {
            if (path[i].x == 0 && path[i].y == 0) break;
            printf("(%d, %d) ", path[i].x, path[i].y);
        }
        printf("\n");
    } else {
        printf("No route found.\n");
    }

    return 0;
}