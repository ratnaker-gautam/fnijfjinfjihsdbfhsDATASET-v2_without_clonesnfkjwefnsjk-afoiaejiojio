//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: authentic
#include <stdio.h>
#include <stdlib.h>

#define N 10 // Size of the maze
#define PATH ' '
#define WALL '#'
#define START 'S'
#define END 'E'

// Function to print the maze
void printMaze(char maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

// Function to check if the position is valid
int isSafe(int x, int y, char maze[N][N], int visited[N][N]) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] != WALL && !visited[x][y]);
}

// Depth-First Search to find the path
int findPath(char maze[N][N], int x, int y, int visited[N][N]) {
    // Base case: if we are at the end
    if (maze[x][y] == END) {
        return 1; // Path found
    }

    // Mark the cell as visited
    visited[x][y] = 1;

    // Move in all possible directions
    int row[] = { -1, 0, 0, 1 };
    int col[] = { 0, -1, 1, 0 }; // Up, Left, Right, Down

    for (int i = 0; i < 4; i++) {
        int newX = x + row[i];
        int newY = y + col[i];

        if (isSafe(newX, newY, maze, visited)) {
            if (findPath(maze, newX, newY, visited)) {
                return 1; // If path found, return
            }
        }
    }

    // Unmark the cell (backtrack)
    visited[x][y] = 0;
    return 0; // No path found
}

// Function to initialize the maze
void initializeMaze(char maze[N][N]) {
    char temp[N][N] = {
        { '#', '#', '#', '#', '#', '#', '#', '#', '#', '#' },
        { '#', 'S', ' ', ' ', '#', ' ', ' ', ' ', 'E', '#' },
        { '#', '#', '#', ' ', '#', '#', '#', '#', '#', '#' },
        { '#', ' ', ' ', ' ', ' ', ' ', '#', ' ', ' ', '#' },
        { '#', '#', '#', '#', ' ', '#', '#', ' ', '#', '#' },
        { '#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#', '#' },
        { '#', '#', '#', '#', '#', '#', '#', ' ', '#', '#' },
        { '#', ' ', ' ',       ' ', ' ', ' ', ' ', ' ', '#' },
        { '#', '#', '#', '#', '#', '#', '#', '#', '#', '#' },
        { '#', '#', '#', '#', '#', '#', '#', '#', '#', '#' }
    };
    
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            maze[i][j] = temp[i][j];
        }
    }
}

// Main function
int main() {
    char maze[N][N];
    initializeMaze(maze);
    
    int visited[N][N] = {0};
    
    printf("Initial maze:\n");
    printMaze(maze);
    
    int startX = 1, startY = 1; // Starting position (S)
    
    if (findPath(maze, startX, startY, visited)) {
        printf("Path found from 'S' to 'E'.\n");
    } else {
        printf("No path found from 'S' to 'E'.\n");
    }

    return 0;
}