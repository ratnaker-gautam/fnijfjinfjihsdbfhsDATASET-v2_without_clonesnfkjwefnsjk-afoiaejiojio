//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: careful
#include <stdio.h>
#include <stdbool.h>

#define N 5 // Define the size of the maze

// A utility function to print the maze
void printMaze(char maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

// A utility function to check if a position is valid for moving
bool isSafe(int x, int y, char maze[N][N], bool visited[N][N]) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == '0' && !visited[x][y]);
}

// A recursive function to solve the maze using DFS
bool solveMazeUtil(int x, int y, char maze[N][N], bool visited[N][N], char solution[N][N]) {
    // If we reach the bottom right corner (goal), we are done
    if (x == N-1 && y == N-1) {
        solution[x][y] = '1'; // mark the solution path
        return true;
    }

    // Check if we can move to the current cell
    if (isSafe(x, y, maze, visited)) {
        // Mark the cell as part of the solution path
        visited[x][y] = true;
        solution[x][y] = '1';

        // Move forward in the x direction
        if (solveMazeUtil(x + 1, y, maze, visited, solution)) {
            return true;
        }

        // If moving in x does not lead to a solution then move in y direction
        if (solveMazeUtil(x, y + 1, maze, visited, solution)) {
            return true;
        }

        // If moving in y direction does not lead to a solution then move in reverse x direction
        if (solveMazeUtil(x - 1, y, maze, visited, solution)) {
            return true;
        }

        // If moving in reverse x direction does not lead to a solution then move in reverse y direction
        if (solveMazeUtil(x, y - 1, maze, visited, solution)) {
            return true;
        }

        // Backtrack: unmark this cell as part of the solution path
        visited[x][y] = false;
        solution[x][y] = '0';
    }

    return false; // Backtracking
}

// This function solves the maze problem using DFS
void solveMaze(char maze[N][N]) {
    bool visited[N][N]; // To keep track of visited cells
    char solution[N][N]; // To store the solution path

    // Initialize the visited array
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            visited[i][j] = false;
            solution[i][j] = '0'; // Mark all cells in solution as not part of solution
        }
    }

    // If a solution exists, mark the solution in the solution array
    if (!solveMazeUtil(0, 0, maze, visited, solution)) {
        printf("No solution exists\n");
    } else {
        printf("Path through the maze:\n");
        printMaze(solution);
    }
}

int main() {
    char maze[N][N] = {
        {'0', '0', '1', '0', '0'},
        {'1', '0', '1', '1', '0'},
        {'0', '0', '0', '1', '0'},
        {'0', '1', '0', '0', '0'},
        {'0', '1', '1', '1', '0'}
    };

    printf("Maze:\n");
    printMaze(maze);

    solveMaze(maze);
    return 0;
}