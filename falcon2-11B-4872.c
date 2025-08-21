//Falcon2-11B DATASET v1.0 Category: Maze Route Finder ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>

// Function to initialize a maze
void init_maze(int **maze, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        maze[i] = malloc(sizeof(int) * cols);
        for (int j = 0; j < cols; j++) {
            maze[i][j] = -1;
        }
    }
}

// Function to solve the maze
bool solve_maze(int **maze, int rows, int cols) {
    // Initialize the starting point
    int start_row = 0;
    int start_col = 0;

    // Find the starting point
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (maze[i][j] == 0) {
                start_row = i;
                start_col = j;
                break;
            }
        }
    }

    // Initialize the visited array
    bool *visited = calloc(rows * cols, sizeof(bool));
    for (int i = 0; i < rows * cols; i++) {
        visited[i] = false;
    }

    // Mark the starting point as visited
    visited[start_row * cols + start_col] = true;

    // Mark the adjacent cells as unvisited
    int r = start_row;
    int c = start_col;
    while (r < rows && c < cols) {
        if (maze[r][c] == 0) {
            visited[r * cols + c] = true;
            maze[r][c] = -1; // Mark the cell as visited
        }
        if (r > 0 && maze[r - 1][c] == 0 &&!visited[r - 1 * cols + c]) {
            maze[r - 1][c] = -1; // Mark the cell as visited
            visited[r - 1 * cols + c] = true;
            r--;
        }
        if (c > 0 && maze[r][c - 1] == 0 &&!visited[r * cols + c - 1]) {
            maze[r][c - 1] = -1; // Mark the cell as visited
            visited[r * cols + c - 1] = true;
            c--;
        }
        if (r < rows - 1 && maze[r + 1][c] == 0 &&!visited[r + 1 * cols + c]) {
            maze[r + 1][c] = -1; // Mark the cell as visited
            visited[r + 1 * cols + c] = true;
            r++;
        }
        if (c < cols - 1 && maze[r][c + 1] == 0 &&!visited[r * cols + c + 1]) {
            maze[r][c + 1] = -1; // Mark the cell as visited
            visited[r * cols + c + 1] = true;
            c++;
        }
    }

    // Check if the maze is solved
    for (int i = 0; i < rows * cols; i++) {
        if (!visited[i]) {
            return false;
        }
    }
    return true;
}

// Main function
int main() {
    // Get the number of rows and columns
    int rows, cols;
    printf("Enter the number of rows: ");
    scanf("%d", &rows);
    printf("Enter the number of columns: ");
    scanf("%d", &cols);

    // Initialize the maze
    int **maze = malloc(rows * sizeof(int *));
    for (int i = 0; i < rows; i++) {
        maze[i] = malloc(cols * sizeof(int));
        for (int j = 0; j < cols; j++) {
            maze[i][j] = -1;
        }
    }

    // Initialize the maze
    init_maze(maze, rows, cols);

    // Solve the maze
    bool solved = solve_maze(maze, rows, cols);

    // Print the maze
    printf("Maze: \n");
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d ", maze[i][j]);
        }
        printf("\n");
    }

    // Free the memory
    for (int i = 0; i < rows; i++) {
        free(maze[i]);
    }
    free(maze);

    return 0;
}