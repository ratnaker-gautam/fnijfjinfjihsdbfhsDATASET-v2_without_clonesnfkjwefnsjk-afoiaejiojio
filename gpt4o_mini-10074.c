//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

void initialize_board(int board[HEIGHT][WIDTH]);
void display_board(int board[HEIGHT][WIDTH]);
void update_board(int current[HEIGHT][WIDTH], int next[HEIGHT][WIDTH]);
int count_neighbors(int board[HEIGHT][WIDTH], int x, int y);

int main() {
    int current[HEIGHT][WIDTH], next[HEIGHT][WIDTH];
    
    // Seed for random number generation
    srand(time(NULL));
    
    // Initialize the board with random living/dead cells
    initialize_board(current);
    
    while (1) {
        // Display the current board
        display_board(current);
        
        // Update the board to the next generation
        update_board(current, next);
        
        // Copy the next board to the current board
        for (int row = 0; row < HEIGHT; row++) {
            for (int col = 0; col < WIDTH; col++) {
                current[row][col] = next[row][col];
            }
        }
        
        // Pause for a moment
        usleep(200000); // Sleep for 200 milliseconds
    }

    return 0;
}

void initialize_board(int board[HEIGHT][WIDTH]) {
    for (int row = 0; row < HEIGHT; row++) {
        for (int col = 0; col < WIDTH; col++) {
            board[row][col] = rand() % 2; // Randomly set cell to 0 (dead) or 1 (alive)
        }
    }
}

void display_board(int board[HEIGHT][WIDTH]) {
    system("clear"); // Clear the terminal

    for (int row = 0; row < HEIGHT; row++) {
        for (int col = 0; col < WIDTH; col++) {
            if (board[row][col]) {
                printf("█ "); // Alive cell
            } else {
                printf("  "); // Dead cell
            }
        }
        printf("\n");
    }
}

void update_board(int current[HEIGHT][WIDTH], int next[HEIGHT][WIDTH]) {
    for (int row = 0; row < HEIGHT; row++) {
        for (int col = 0; col < WIDTH; col++) {
            int alive_neigh = count_neighbors(current, row, col);
            
            // Apply the rules of the Game of Life
            if (current[row][col] == 1) {
                // Rule 1 or 3: Any live cell with 2 or 3 live neighbors survives
                if (alive_neigh < 2 || alive_neigh > 3) {
                    next[row][col] = 0; // Cell dies
                } else {
                    next[row][col] = 1; // Cell lives
                }
            } else {
                // Rule 4: Any dead cell with exactly 3 live neighbors becomes a live cell
                if (alive_neigh == 3) {
                    next[row][col] = 1; // Cell becomes alive
                } else {
                    next[row][col] = 0; // Cell remains dead
                }
            }
        }
    }
}

int count_neighbors(int board[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    
    // Check all 8 neighboring cells
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) {
                continue; // Skip the cell itself
            }
            int neighbor_x = x + i;
            int neighbor_y = y + j;

            // Count if the neighbor is within bounds and alive
            if (neighbor_x >= 0 && neighbor_x < HEIGHT && neighbor_y >= 0 && neighbor_y < WIDTH) {
                count += board[neighbor_x][neighbor_y];
            }
        }
    }
    return count;
}