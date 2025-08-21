//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a maze
void generate_maze(int rows, int cols) {
    // Initialize maze array
    int maze[rows][cols];
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            maze[i][j] = 0;
        }
    }
    
    // Set up starting point
    int start_row = rand() % rows;
    int start_col = rand() % cols;
    maze[start_row][start_col] = 1;
    
    // Fill in walls
    int i, j;
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            int neighbor_row = (i + 1) % rows;
            int neighbor_col = (j + 1) % cols;
            int total_neighbors = 0;
            if (maze[neighbor_row][neighbor_col] == 0) {
                total_neighbors++;
            }
            if (maze[i][j] == 0 && total_neighbors == 0) {
                maze[i][j] = 1;
            }
        }
    }
    
    // Fill in empty spaces
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            if (maze[i][j] == 0) {
                int neighbor_row = (i + 1) % rows;
                int neighbor_col = (j + 1) % cols;
                if (maze[neighbor_row][neighbor_col] == 0) {
                    maze[i][j] = 1;
                }
            }
        }
    }
    
    // Print maze
    printf("Maze:\n");
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            printf("%d ", maze[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Generate maze
    srand(time(NULL));
    int rows = 10;
    int cols = 10;
    generate_maze(rows, cols);
    return 0;
}