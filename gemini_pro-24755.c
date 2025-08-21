//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int main(void)
{
	int grid[HEIGHT][WIDTH];
	int next[HEIGHT][WIDTH];
	int i, j, k, l;

	// Initialize the grid
	for (i = 0; i < HEIGHT; i++) {
		for (j = 0; j < WIDTH; j++) {
			grid[i][j] = rand() % 2;
		}
	}

	// Main loop
	while (1) {
		// Calculate the next generation
		for (i = 0; i < HEIGHT; i++) {
			for (j = 0; j < WIDTH; j++) {
				int count = 0;

				// Count the number of alive neighbors
				for (k = -1; k <= 1; k++) {
					for (l = -1; l <= 1; l++) {
						if (i + k >= 0 && i + k < HEIGHT &&
						    j + l >= 0 && j + l < WIDTH &&
						    grid[i + k][j + l]) {
							count++;
						}
					}
				}

				// Apply the rules of the game
				if (grid[i][j] && count < 2) {
					next[i][j] = 0;
				} else if (grid[i][j] && count > 3) {
					next[i][j] = 0;
				} else if (!grid[i][j] && count == 3) {
					next[i][j] = 1;
				} else {
					next[i][j] = grid[i][j];
				}
			}
		}

		// Copy the next generation to the grid
		for (i = 0; i < HEIGHT; i++) {
			for (j = 0; j < WIDTH; j++) {
				grid[i][j] = next[i][j];
			}
		}

		// Draw the grid
		for (i = 0; i < HEIGHT; i++) {
			for (j = 0; j < WIDTH; j++) {
				printf("%c", grid[i][j] ? '*' : ' ');
			}
			printf("\n");
		}

		// Wait for a key press
		//while (getchar() != '\n');

		usleep(50000); // 50 milliseconds
	}

	return 0;
}