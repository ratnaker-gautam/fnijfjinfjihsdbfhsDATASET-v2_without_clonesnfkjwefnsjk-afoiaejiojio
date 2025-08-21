//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>

// Linus Torvalds style: no curly braces, no semicolons, lots of cursing
#define BUG() do { fprintf(stderr, "FUCK! %s\n", __func__); abort(); } while (0)

// Percolation grid
#define GRID_SIZE 20
int grid[GRID_SIZE][GRID_SIZE];

// Initialize grid
void init_grid() {
	for (int i = 0; i < GRID_SIZE; i++) {
		for (int j = 0; j < GRID_SIZE; j++) {
			grid[i][j] = rand() % 2;
		}
	}
}

// Print grid
void print_grid() {
	for (int i = 0; i < GRID_SIZE; i++) {
		for (int j = 0; j < GRID_SIZE; j++) {
			printf("%d ", grid[i][j]);
		}
		printf("\n");
	}
}

// Check if site is open
int is_open(int i, int j) {
	if (i < 0 || i >= GRID_SIZE || j < 0 || j >= GRID_SIZE)
		BUG();
	return grid[i][j];
}

// Check if site percolates
int percolates(int i, int j) {
	if (i == GRID_SIZE - 1 && is_open(i, j))
		return 1;
	if (is_open(i, j)) {
		return percolates(i + 1, j) || percolates(i - 1, j) || percolates(i, j + 1) || percolates(i, j - 1);
	}
	return 0;
}

// Main function
int main() {
	// Seed random number generator
	srand(42);

	// Initialize grid
	init_grid();

	// Print grid
	print_grid();

	// Check if grid percolates
	if (percolates(0, 0))
		printf("Grid percolates\n");
	else
		printf("Grid does not percolate\n");

	return 0;
}