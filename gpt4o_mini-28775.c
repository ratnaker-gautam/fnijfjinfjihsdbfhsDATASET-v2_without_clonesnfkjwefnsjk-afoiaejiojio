//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>

#define N 10

// Function prototypes
void printMaze(char maze[N][N]);
int findPath(char maze[N][N], int x, int y, char path[N][N]);

// Directions
int dirX[] = { 0, 1, 0, -1 }; // Right, Down, Left, Up
int dirY[] = { 1, 0, -1, 0 }; // Right, Down, Left, Up

int main() {
    char maze[N][N] = {
        {'S', '0', '1', '1', '0', '0', '0', '1', '1', 'E'},
        {'0', '0', '1', '0', '0', '1', '0', '0', '1', '1'},
        {'1', '0', '1', '0', '1', '1', '1', '0', '0', '1'},
        {'1', '0', '0', '0', '0', '0', '1', '1', '1', '1'},
        {'0', '0', '1', '1', '1', '0', '0', '0', '0', '1'},
        {'1', '1', '0', '1', '0', '1', '1', '1', '0', '1'},
        {'0', '0', '0', '1', '0', '0', '0', '0', '0', '0'},
        {'1', '1', '0', '1', '1', '1', '1', '1', '1', '1'},
        {'0', '0', '0', '0', '0', '0', '0', '0', '0', '0'},
        {'1', '1', '1', '1', '1', '1', '1', '1', '1', '1'}
    };

    char path[N][N] = {' '}; // To store the path
    
    printMaze(maze);
    
    // Start finding the path from (0, 0)
    if (findPath(maze, 0, 0, path)) {
        printf("Path found:\n");
        printMaze(path);
    } else {
        printf("No path found!\n");
    }
    
    return 0;
}

// Function to print maze
void printMaze(char maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (maze[i][j] == '0' || maze[i][j] == '1' || maze[i][j] == 'S' || maze[i][j] == 'E') {
                printf("%c ", maze[i][j]);
            } else {
                printf(". "); // Print path as dot
            }
        }
        printf("\n");
    }
}

// Backtracking path finder function
int findPath(char maze[N][N], int x, int y, char path[N][N]) {
    if (x < 0 || x >= N || y < 0 || y >= N) return 0; // Out of bounds
    if (maze[x][y] == '1' || path[x][y] == '.') return 0; // Wall or already visited

    path[x][y] = '.'; // Mark path

    if (maze[x][y] == 'E') return 1; // Exit found

    // Explore neighbors
    for (int dir = 0; dir < 4; dir++) {
        if (findPath(maze, x + dirX[dir], y + dirY[dir], path)) {
            return 1;
        }
    }

    path[x][y] = ' '; // Unmark if not successful
    return 0;
}