//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define OPEN 1
#define BLOCKED 0
#define SIZE 10  // You can change this for a larger grid

// Function to print the grid
void printGrid(int grid[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == OPEN) {
                printf(". ");  // Open site
            } else {
                printf("# ");  // Blocked site
            }
        }
        printf("\n");
    }
}

// Function to check if the system percolates
int doesPercolate(int grid[SIZE][SIZE]) {
    for (int col = 0; col < SIZE; col++) {
        if (grid[0][col] == OPEN) {
            // Start DFS from this open top site
            int visited[SIZE][SIZE] = {0};  // Visited array to track visited sites
            int stack[SIZE * SIZE][2];      // Stack for DFS
            int top = -1;

            stack[++top][0] = 0;  // Start from the top row
            stack[top][1] = col;

            while (top != -1) {
                int x = stack[top][0];
                int y = stack[top--][1];  // Pop from stack

                if (x == SIZE - 1) {
                    // We reached the bottom
                    return 1;  // Percolates
                }

                // Check 4 directions
                for (int dx = -1; dx <= 1; dx++) {
                    for (int dy = -1; dy <= 1; dy++) {
                        if (abs(dx) + abs(dy) == 1) {  // Ensure it's a valid move
                            int newX = x + dx;
                            int newY = y + dy;
                            if (newX >= 0 && newX < SIZE && newY >= 0 && newY < SIZE && 
                                grid[newX][newY] == OPEN && !visited[newX][newY]) {
                                visited[newX][newY] = 1;  // Mark as visited
                                stack[++top][0] = newX;  // Push new position
                                stack[top][1] = newY;
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;  // Does not percolate
}

int main() {
    srand(time(NULL));

    int grid[SIZE][SIZE];

    // Initialize the grid with random openings and blockages
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = rand() % 2;  // Randomly assign OPEN or BLOCKED
        }
    }

    // Print the initial grid
    printf("Initial Grid:\n");
    printGrid(grid);

    // Check if the system percolates
    if (doesPercolate(grid)) {
        printf("The system percolates!\n");
    } else {
        printf("The system does not percolate.\n");
    }

    return 0;
}