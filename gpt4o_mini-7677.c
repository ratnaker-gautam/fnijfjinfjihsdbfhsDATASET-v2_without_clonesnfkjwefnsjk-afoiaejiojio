//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 5  // Grid size

// Function to display the maze
void displayMaze(char maze[N][N], bool path[N][N]) {
    printf("Maze:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (path[i][j]) {
                printf(" * ");  // Path taken
            } else {
                printf(" %c ", maze[i][j]);  // Original Maze
            }
        }
        printf("\n");
    }
}

// Function to check if the next move is valid
bool isSafeMove(int x, int y, char maze[N][N], bool visited[N][N]) {
    return (x >= 0 && x < N && y >= 0 && y < N && 
            maze[x][y] == '0' && !visited[x][y]);
}

// Recursive function to find the path in the maze
bool findPath(char maze[N][N], int x, int y, bool visited[N][N]) {
    // If we reach the bottom right corner, return true
    if (x == N - 1 && y == N - 1) {
        visited[x][y] = true;
        return true;
    }

    // Check if this move is valid
    if (isSafeMove(x, y, maze, visited)) {
        visited[x][y] = true;  // Mark the cell as visited

        // Move down
        if (findPath(maze, x + 1, y, visited)) return true;

        // Move right
        if (findPath(maze, x, y + 1, visited)) return true;

        // Move up
        if (findPath(maze, x - 1, y, visited)) return true;

        // Move left
        if (findPath(maze, x, y - 1, visited)) return true;

        // If none of the movements worked out, backtrack:
        visited[x][y] = false;  // Unmark cell
    }
    return false;
}

int main() {
    // Define a maze (0 = path, 1 = wall)
    char maze[N][N] = {
        {'0', '1', '0', '0', '0'},
        {'0', '1', '0', '1', '0'},
        {'0', '0', '0', '1', '0'},
        {'1', '1', '0', '0', '0'},
        {'0', '0', '0', '1', '0'}
    };

    // Create a visited array
    bool visited[N][N] = { false };
    // Try to find the solution
    if (findPath(maze, 0, 0, visited)) {
        printf("Path found:\n");
        displayMaze(maze, visited);
    } else {
        printf("No path found!\n");
    }

    return 0;
}