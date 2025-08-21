//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: beginner-friendly
#include <stdio.h>
#include <stdbool.h>

#define N 5
#define M 5

// Function to print the maze with the path
void printMaze(int maze[N][M]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (maze[i][j] == 1) {
                printf("1 "); // Wall
            } else {
                printf("0 "); // Path or visited
            }
        }
        printf("\n");
    }
    printf("\n");
}

// Function to check if a move is valid
bool isSafe(int maze[N][M], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < M && maze[x][y] == 0);
}

// DFS function to find path
bool findPath(int maze[N][M], int x, int y, int solution[N][M]) {
    // Check if we reached the destination
    if (x == N - 1 && y == M - 1) {
        solution[x][y] = 1;
        return true;
    }

    // Check if the current position is valid
    if (isSafe(maze, x, y)) {
        // Mark the cell as part of the solution path
        solution[x][y] = 1;

        // Move right
        if (findPath(maze, x, y + 1, solution)) {
            return true;
        }
        // Move down
        if (findPath(maze, x + 1, y, solution)) {
            return true;
        }
        // Move left
        if (findPath(maze, x, y - 1, solution)) {
            return true;
        }
        // Move up
        if (findPath(maze, x - 1, y, solution)) {
            return true;
        }

        // If none of the above movements work, backtrack
        solution[x][y] = 0;
        return false;
    }
    return false;
}

int main() {
    // Define the maze (0 = path, 1 = wall)
    int maze[N][M] = {
        {0, 1, 0, 0, 0},
        {0, 1, 0, 1, 0},
        {0, 0, 0, 1, 0},
        {1, 1, 0, 1, 0},
        {0, 0, 0, 0, 0}
    };

    int solution[N][M] = {0}; // Initialize the solution path array

    printf("Original Maze:\n");
    printMaze(maze);

    if (findPath(maze, 0, 0, solution)) {
        printf("Path from start to end found:\n");
        printMaze(solution);
    } else {
        printf("No path exists from start to end.\n");
    }

    return 0;
}