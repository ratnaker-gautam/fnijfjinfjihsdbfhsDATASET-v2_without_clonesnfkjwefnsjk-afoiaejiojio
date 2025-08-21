//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10
#define PERCOLATION_THRESHOLD 0.5

typedef struct {
    int grid[SIZE][SIZE];
    int visited[SIZE][SIZE];
    int dir[4][2]; // Directions: right, down, left, up
} Kingdom;

void initialize_kingdom(Kingdom *kingdom) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            kingdom->grid[i][j] = (rand() / (float)RAND_MAX) < PERCOLATION_THRESHOLD ? 1 : 0;
            kingdom->visited[i][j] = 0;
        }
    }

    // Directions: right, down, left, up
    kingdom->dir[0][0] = 0; kingdom->dir[0][1] = 1;
    kingdom->dir[1][0] = 1; kingdom->dir[1][1] = 0;
    kingdom->dir[2][0] = 0; kingdom->dir[2][1] = -1;
    kingdom->dir[3][0] = -1; kingdom->dir[3][1] = 0;
}

void print_kingdom(Kingdom *kingdom) {
    printf("The Kingdom's Grid:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", kingdom->grid[i][j]);
        }
        printf("\n");
    }
}

int is_valid(int row, int col) {
    return (row >= 0 && row < SIZE && col >= 0 && col < SIZE);
}

void flood_fill(Kingdom *kingdom, int row, int col) {
    // Mark this cell as visited
    kingdom->visited[row][col] = 1;

    // Explore all four directions
    for (int i = 0; i < 4; i++) {
        int newRow = row + kingdom->dir[i][0];
        int newCol = col + kingdom->dir[i][1];

        if (is_valid(newRow, newCol) && kingdom->grid[newRow][newCol] == 1 && !kingdom->visited[newRow][newCol]) {
            flood_fill(kingdom, newRow, newCol);
        }
    }
}

int check_percolation(Kingdom *kingdom) {
    // Start flood fill from the top row
    for (int j = 0; j < SIZE; j++) {
        if (kingdom->grid[0][j] == 1 && !kingdom->visited[0][j]) {
            flood_fill(kingdom, 0, j);
        }
    }

    // Check if any cell in the bottom row is visited
    for (int j = 0; j < SIZE; j++) {
        if (kingdom->visited[SIZE - 1][j]) {
            return 1; // Percolation occurs
        }
    }

    return 0; // No percolation
}

int main() {
    srand(time(0)); // Seed for random number generation

    Kingdom kingdom;
    initialize_kingdom(&kingdom);

    print_kingdom(&kingdom);
    
    // Check for percolation
    if (check_percolation(&kingdom)) {
        printf("The Kingdom finds a way to percolate through the lands!\n");
    } else {
        printf("Alas, the percolation has failed to manifest in the Kingdom's lands.\n");
    }

    return 0;
}