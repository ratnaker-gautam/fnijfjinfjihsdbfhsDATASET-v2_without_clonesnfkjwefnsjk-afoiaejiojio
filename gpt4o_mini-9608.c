//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: accurate
#include <stdio.h>
#include <stdlib.h>

#define N 5 // Size of the maze

// Directions to move in the maze (right, down, left, up)
int row[] = {0, 1, 0, -1};
int col[] = {1, 0, -1, 0};

// Function to check if the cell is valid for movement
int isSafe(int maze[N][N], int x, int y, int visited[N][N]) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 0 && !visited[x][y]);
}

// Function to solve the maze using DFS
int solveMazeUtil(int maze[N][N], int x, int y, int visited[N][N], int solution[N][N]) {
    // If destination is reached
    if (x == N - 1 && y == N - 1) {
        solution[x][y] = 1; // Mark the solution path
        return 1;
    }

    // Check if moving to (x, y) is safe
    if (isSafe(maze, x, y, visited)) {
        visited[x][y] = 1; // Mark the cell as visited
        solution[x][y] = 1; // Mark the solution path

        // Try moving in all four possible directions
        for (int i = 0; i < 4; i++) {
            if (solveMazeUtil(maze, x + row[i], y + col[i], visited, solution)) {
                return 1; // If moving in that direction solved the maze
            }
        }

        // If none of the directions work, backtrack
        solution[x][y] = 0; // Unmark this cell
    }

    return 0; // No solution found from this path
}

// Function to print the solution path
void printSolution(int solution[N][N]) {
    printf("Solution Path:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf(" %d ", solution[i][j]);
        }
        printf("\n");
    }
}

// Main function to solve the maze
void solveMaze(int maze[N][N]) {
    int visited[N][N] = {0}; // Create a visited array to keep track of visited cells
    int solution[N][N] = {0}; // Solution path array

    // Start solving the maze from the top left corner
    if (solveMazeUtil(maze, 0, 0, visited, solution) == 0) {
        printf("No solution exists\n");
    } else {
        printSolution(solution); // Print the solution if found
    }
}

// Driver code
int main() {
    int maze[N][N] = {
        {0, 1, 0, 0, 0},
        {0, 1, 0, 1, 0},
        {0, 0, 0, 1, 0},
        {0, 1, 0, 0, 0},
        {0, 0, 1, 1, 0}
    };

    solveMaze(maze); // Solve the maze

    return 0;
}