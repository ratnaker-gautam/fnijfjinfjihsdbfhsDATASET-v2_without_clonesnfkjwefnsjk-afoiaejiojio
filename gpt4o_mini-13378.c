//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 20

// Function prototypes
void initialize_board(int board[HEIGHT][WIDTH]);
void print_board(int board[HEIGHT][WIDTH]);
void update_board(int current[HEIGHT][WIDTH], int next[HEIGHT][WIDTH]);
int count_neighbors(int board[HEIGHT][WIDTH], int x, int y);

// Main function
int main() {
    int current[HEIGHT][WIDTH];
    int next[HEIGHT][WIDTH];

    initialize_board(current);

    while (1) {
        print_board(current);
        update_board(current, next);

        // Swap current and next for next generation
        for (int i = 0; i < HEIGHT; ++i) {
            for (int j = 0; j < WIDTH; ++j) {
                current[i][j] = next[i][j];
            }
        }

        // Sleep for half a second
        usleep(500000);
        system("clear");
    }

    return 0;
}

// Initialize the board with a glider pattern
void initialize_board(int board[HEIGHT][WIDTH]) {
    // Clear the board
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            board[i][j] = 0;
        }
    }

    // Add a glider pattern
    board[1][2] = 1;
    board[2][3] = 1;
    board[3][1] = 1;
    board[3][2] = 1;
    board[3][3] = 1;
}

// Print the current state of the board
void print_board(int board[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            printf("%s", board[i][j] ? "██" : "  ");
        }
        printf("\n");
    }
    printf("\n");
}

// Update the board based on the Game of Life rules
void update_board(int current[HEIGHT][WIDTH], int next[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            int alive_neighbors = count_neighbors(current, i, j);

            if (current[i][j] == 1) {
                // Cell is currently alive
                if (alive_neighbors < 2 || alive_neighbors > 3) {
                    next[i][j] = 0;  // Cell dies
                } else {
                    next[i][j] = 1;  // Cell lives
                }
            } else {
                // Cell is currently dead
                if (alive_neighbors == 3) {
                    next[i][j] = 1;  // Cell becomes alive
                } else {
                    next[i][j] = 0;  // Cell remains dead
                }
            }
        }
    }
}

// Count the number of alive neighbors for a given cell
int count_neighbors(int board[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; ++i) {
        for (int j = -1; j <= 1; ++j) {
            if (i == 0 && j == 0) {
                continue;  // Skip the cell itself
            }

            int new_x = x + i;
            int new_y = y + j;

            // Check if the neighbor is within bounds
            if (new_x >= 0 && new_x < HEIGHT && new_y >= 0 && new_y < WIDTH) {
                count += board[new_x][new_y];
            }
        }
    }
    return count;
}