//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 10
#define PERCOLATION_THRESHOLD 0.5927

typedef struct {
	int open;
	int visited;
} Site;

Site grid[GRID_SIZE][GRID_SIZE];

int main() {
	srand(time(NULL));

	// Open sites randomly
	for (int i = 0; i < GRID_SIZE; i++) {
		for (int j = 0; j < GRID_SIZE; j++) {
			grid[i][j].open = (rand() % 100) < 50;
		}
	}

	// Mark all sites as unvisited
	for (int i = 0; i < GRID_SIZE; i++) {
		for (int j = 0; j < GRID_SIZE; j++) {
			grid[i][j].visited = 0;
		}
	}

	// Iterate over each site
	for (int i = 0; i < GRID_SIZE; i++) {
		for (int j = 0; j < GRID_SIZE; j++) {
			// If the site is open and unvisited, perform a DFS
			if (grid[i][j].open && !grid[i][j].visited) {
				int count = 0;
				dfs(i, j, &count);

				// If the DFS visited enough sites, the grid percolates
				if (count >= GRID_SIZE) {
					printf("The grid percolates!\n");
					return 0;
				}
			}
		}
	}

	// If no paths of open sites percolate across the grid, it does not percolate
	printf("The grid does not percolate.\n");
	return 0;
}

// Depth-first search to count the number of contiguous open sites
void dfs(int x, int y, int *count) {
	// Mark the site as visited
	grid[x][y].visited = 1;

	// Increment the count of open sites
	(*count)++;

	// Recursively visit all adjacent open sites
	if (x > 0 && grid[x - 1][y].open && !grid[x - 1][y].visited) {
		dfs(x - 1, y, count);
	}
	if (x < GRID_SIZE - 1 && grid[x + 1][y].open && !grid[x + 1][y].visited) {
		dfs(x + 1, y, count);
	}
	if (y > 0 && grid[x][y - 1].open && !grid[x][y - 1].visited) {
		dfs(x, y - 1, count);
	}
	if (y < GRID_SIZE - 1 && grid[x][y + 1].open && !grid[x][y + 1].visited) {
		dfs(x, y + 1, count);
	}
}