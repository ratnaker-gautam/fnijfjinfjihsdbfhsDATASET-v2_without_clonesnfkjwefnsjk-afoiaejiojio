//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: grateful
#include <stdio.h>
#include <stdlib.h>

#define N 5
#define M 5

// Direction arrays
int rowDir[] = { -1, 0, 1, 0 }; // Up, Right, Down, Left
int colDir[] = { 0, 1, 0, -1 };

// Function Declarations
void printMaze(char maze[N][M]);
int isSafe(int x, int y, char maze[N][M], int visited[N][M]);
int solveMazeUtil(char maze[N][M], int x, int y, int visited[N][M]);
void findRouteInMaze(char maze[N][M]);

int main() {
    // Maze representation: 1 is the path, 0 is a wall
    char maze[N][M] = {
        { '1', '0', '1', '1', '1' },
        { '1', '0', '0', '0', '1' },
        { '1', '1', '1', '0', '1' },
        { '0', '0', '0', '1', '1' },
        { '1', '1', '1', '1', 'E' }
    };

    printf("Original Maze:\n");
    printMaze(maze);
    
    findRouteInMaze(maze);

    return 0;
}

// Function to print the maze 
void printMaze(char maze[N][M]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a cell is safe to visit
int isSafe(int x, int y, char maze[N][M], int visited[N][M]) {
    return (x >= 0 && x < N && y >= 0 && y < M &&
            maze[x][y] != '0' && visited[x][y] == 0);
}

// Recursive utility function to solve the maze
int solveMazeUtil(char maze[N][M], int x, int y, int visited[N][M]) {
    if (maze[x][y] == 'E') { // Check if we reach the end
        return 1;
    } 
    
    visited[x][y] = 1; // Mark the cell as visited

    // Explore all four directions
    for (int dir = 0; dir < 4; dir++) {
        int newX = x + rowDir[dir];
        int newY = y + colDir[dir];

        if (isSafe(newX, newY, maze, visited)) {
            if (solveMazeUtil(maze, newX, newY, visited) == 1) {
                return 1; // Return true if the path is found
            }
        }
    }

    visited[x][y] = 0; // Unmark the cell (backtrack)
    return 0; // Return false if no path found
}

// Function to find and display a route in the maze
void findRouteInMaze(char maze[N][M]) {
    int visited[N][M] = { {0} }; // Initialize visited array to zero

    // Start from the top-left corner of the maze
    if (solveMazeUtil(maze, 0, 0, visited) == 0) {
        printf("No route found in the maze.\n");
    } else {
        printf("A route exists in the maze!\n");
        // You can further customize this to visualize the path found
    }
}