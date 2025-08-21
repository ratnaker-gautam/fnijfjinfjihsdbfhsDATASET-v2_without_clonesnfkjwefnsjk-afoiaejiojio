//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>

#define N 5
#define M 5

// Directions for moving in the maze (right, down, left, up)
int dirX[] = {0, 1, 0, -1};
int dirY[] = {1, 0, -1, 0};

// Function to print the maze
void printMaze(int maze[N][M], int solution[N][M]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (solution[i][j] == 1) {
                printf(" * ");  // Solution path
            } else {
                printf(" %d ", maze[i][j]);
            }
        }
        printf("\n");
    }
}

// Utility function to check if (x, y) is a valid move
int isSafe(int maze[N][M], int x, int y, int visited[N][M]) {
    return (x >= 0 && x < N && y >= 0 && y < M && 
            maze[x][y] == 0 && visited[x][y] == 0);
}

// Depth-First Search (DFS) to find the path
int solveMaze(int maze[N][M], int x, int y, int visited[N][M], int solution[N][M]) {
    // If we reach the bottom-right corner
    if (x == N - 1 && y == M - 1) {
        solution[x][y] = 1;  // Mark this cell in the solution
        return 1;
    }

    // Check if the current cell is safe
    if (isSafe(maze, x, y, visited)) {
        // Mark this cell as part of the solution path
        visited[x][y] = 1;
        solution[x][y] = 1;

        // Explore all four directions
        for (int i = 0; i < 4; i++) {
            int newX = x + dirX[i];
            int newY = y + dirY[i];

            // Recur to check if this path leads to a solution
            if (solveMaze(maze, newX, newY, visited, solution)) {
                return 1;
            }
        }

        // Backtrack if no path was found
        solution[x][y] = 0;
        visited[x][y] = 0;
    }
    return 0;
}

int main() {
    // Representation of the maze: 0 = path, 1 = wall
    int maze[N][M] = {
        {0, 1, 0, 0, 0},
        {0, 1, 0, 1, 0},
        {0, 0, 0, 1, 0},
        {1, 1, 0, 0, 0},
        {0, 0, 1, 1, 0}
    };

    int visited[N][M] = {0};       // Track visited cells
    int solution[N][M] = {0};      // Store the solution path

    printf("Maze:\n");
    printMaze(maze, solution);

    if (solveMaze(maze, 0, 0, visited, solution)) {
        printf("\nA path to the treasure has been found!\n");
        printf("Solution Path:\n");
        printMaze(maze, solution);
    } else {
        printf("\nNo path exists to the treasure!\n");
    }

    return 0;
}