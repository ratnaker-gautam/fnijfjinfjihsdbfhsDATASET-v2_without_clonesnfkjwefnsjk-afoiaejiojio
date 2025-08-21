//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

#define N 5  // Size of the maze
#define PATH '1'  // Path cell
#define WALL '0'  // Wall cell
#define VISITED '.' // Visited cell

void printMaze(char maze[N][N]);
int isSafe(int x, int y, char maze[N][N]);
int solveMazeUtil(char maze[N][N], int x, int y, int path[][N]);
int solveMaze(char maze[N][N]);

int main() {
    // A sample maze where '1' is the path and '0' is the wall
    char maze[N][N] = {
        {'1', '0', '1', '1', '1'},
        {'1', '0', '0', '0', '1'},
        {'1', '1', '1', '0', '1'},
        {'0', '0', '1', '1', '1'},
        {'1', '0', '1', '0', '1'}
    };

    printf("Maze Representation (1 = Path, 0 = Wall):\n");
    printMaze(maze);

    if (solveMaze(maze)) {
        printf("A path was found:\n");
        printMaze(maze);
    } else {
        printf("No path exists.\n");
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

// Function to check if a cell is safe to move to
int isSafe(int x, int y, char maze[N][N]) {
    return (x >= 0 && x < N && y >= 0 && y < N && (maze[x][y] == PATH || maze[x][y] == VISITED));
}

// Utility function to solve the maze using backtracking
int solveMazeUtil(char maze[N][N], int x, int y, int path[][N]) {
    // Check if we have reached the destination
    if (x == N - 1 && y == N - 1) {
        path[x][y] = 1;  // Mark the path
        maze[x][y] = VISITED;  // Mark the cell as part of the path
        return 1;
    }

    // Check if the current cell is safe
    if (isSafe(x, y, maze)) {
        // Mark the cell as visited
        path[x][y] = 1;
        maze[x][y] = VISITED;

        // Move forward in the x direction
        if (solveMazeUtil(maze, x + 1, y, path)) {
            return 1;
        }

        // If moving in the x direction doesn't work, move down in the y direction
        if (solveMazeUtil(maze, x, y + 1, path)) {
            return 1;
        }

        // If moving down doesn't work, move left
        if (solveMazeUtil(maze, x - 1, y, path)) {
            return 1;
        }

        // If none of the directions work out, backtrack
        if (solveMazeUtil(maze, x, y - 1, path)) {
            return 1;
        }

        // Unmark this cell as part of the path as no path was found
        path[x][y] = 0;
        maze[x][y] = PATH;
    }
    return 0;
}

// Function to solve the maze
int solveMaze(char maze[N][N]) {
    int path[N][N] = { {0, 0, 0, 0, 0}, 
                       {0, 0, 0, 0, 0},
                       {0, 0, 0, 0, 0},
                       {0, 0, 0, 0, 0},
                       {0, 0, 0, 0, 0} };

    if (solveMazeUtil(maze, 0, 0, path) == 0) {
        return 0;  // If no solution exists
    }
    return 1;  // If a solution is found
}