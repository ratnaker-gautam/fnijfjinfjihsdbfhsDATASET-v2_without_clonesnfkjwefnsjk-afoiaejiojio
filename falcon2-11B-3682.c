//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 20
#define MAX_COLS 20

int visited[MAX_ROWS][MAX_COLS];
int start_row, start_col, end_row, end_col;

void generate_maze(int rows, int cols) {
    // Initialize the visited array
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            visited[i][j] = 0;
        }
    }

    // Start and end points
    start_row = (rand() % rows) + 1;
    start_col = (rand() % cols) + 1;
    end_row = (rand() % rows) + 1;
    end_col = (rand() % cols) + 1;

    // Generate the maze
    visited[start_row][start_col] = 1;
    generate_maze_recursive(start_row, start_col);

    // Print the maze
    printf("Maze: \n");
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (visited[i][j] == 1) {
                printf("X ");
            } else {
                printf(" _ ");
            }
        }
        printf("\n");
    }
}

void generate_maze_recursive(int row, int col) {
    if (row == end_row && col == end_col) {
        // End point reached
        return;
    }

    // Check if the cell is already visited
    if (visited[row][col] == 1) {
        return;
    }

    // Mark the cell as visited
    visited[row][col] = 1;

    // Generate the maze in all four directions
    generate_maze_recursive(row + 1, col);
    generate_maze_recursive(row - 1, col);
    generate_maze_recursive(row, col + 1);
    generate_maze_recursive(row, col - 1);

    // Unmark the cell as visited
    visited[row][col] = 0;
}

int main() {
    int rows = 20;
    int cols = 20;
    srand(time(NULL));

    generate_maze(rows, cols);

    return 0;
}