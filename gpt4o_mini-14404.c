//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: calm
#include <stdio.h>
#include <stdbool.h>

#define N 5 // Size of the maze

// Directions for moving in the maze
int rowDir[] = { -1, 1, 0, 0 };
int colDir[] = { 0, 0, -1, 1 };

void printMaze(char maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

bool isSafe(int x, int y, char maze[N][N], bool visited[N][N]) {
    return (x >= 0) && (x < N) && (y >= 0) && (y < N) && (maze[x][y] == '0' && !visited[x][y]);
}

bool findPath(char maze[N][N], int x, int y, bool visited[N][N], char solution[N][N]) {
    if (x == N - 1 && y == N - 1) {
        solution[x][y] = '1'; // Mark the path in solution
        return true;
    }

    // Check if the current position is valid
    if (isSafe(x, y, maze, visited)) {
        // Mark the cell as visited
        visited[x][y] = true;
        solution[x][y] = '1'; // Mark the cell in the solution

        // Move in all directions
        for (int i = 0; i < 4; i++) {
            int newX = x + rowDir[i];
            int newY = y + colDir[i];

            if (findPath(maze, newX, newY, visited, solution)) {
                return true;
            }
        }

        // Backtrack: unmark the cell
        visited[x][y] = false;
        solution[x][y] = '0'; // Unmark in the solution
    }

    return false;
}

int main() {
    // The maze, '0' represents paths and '1' represents walls
    char maze[N][N] = {
        {'0', '1', '0', '0', '0'},
        {'0', '1', '0', '1', '0'},
        {'0', '0', '0', '1', '0'},
        {'1', '1', '0', '0', '0'},
        {'0', '1', '1', '1', '0'}
    };

    // To keep track of visited cells
    bool visited[N][N] = { { false } };
    // To keep the solution path
    char solution[N][N] = { { '0' } };

    printf("Original Maze:\n");
    printMaze(maze);

    if (findPath(maze, 0, 0, visited, solution) == false) {
        printf("No solution exists\n");
    } else {
        printf("\nPath to the exit:\n");
        printMaze(solution);
    }

    return 0;
}