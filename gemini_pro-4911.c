//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the game board size
#define BOARD_WIDTH 80
#define BOARD_HEIGHT 25

// Define the cell states
typedef enum {
    CELL_DEAD,
    CELL_ALIVE
} CellState;

// Define the game board
CellState board[BOARD_WIDTH][BOARD_HEIGHT];

// Initialize the game board
void init_board() {
    // Seed the random number generator
    srand(time(NULL));

    // Initialize each cell to a random state
    for (int i = 0; i < BOARD_WIDTH; i++) {
        for (int j = 0; j < BOARD_HEIGHT; j++) {
            board[i][j] = rand() % 2 == 0 ? CELL_DEAD : CELL_ALIVE;
        }
    }
}

// Print the game board
void print_board() {
    for (int i = 0; i < BOARD_WIDTH; i++) {
        for (int j = 0; j < BOARD_HEIGHT; j++) {
            printf("%c", board[i][j] == CELL_DEAD ? ' ' : '*');
        }
        printf("\n");
    }
}

// Update the game board
void update_board() {
    // Create a temporary board to store the new cell states
    CellState temp_board[BOARD_WIDTH][BOARD_HEIGHT];

    // Iterate over each cell on the board
    for (int i = 0; i < BOARD_WIDTH; i++) {
        for (int j = 0; j < BOARD_HEIGHT; j++) {
            // Count the number of living neighbors
            int num_neighbors = 0;
            for (int x = i - 1; x <= i + 1; x++) {
                for (int y = j - 1; y <= j + 1; y++) {
                    // Wrap around the edges of the board
                    int wrapped_x = (x + BOARD_WIDTH) % BOARD_WIDTH;
                    int wrapped_y = (y + BOARD_HEIGHT) % BOARD_HEIGHT;

                    // Count the living neighbor
                    if (board[wrapped_x][wrapped_y] == CELL_ALIVE) {
                        num_neighbors++;
                    }
                }
            }

            // Apply the game of life rules
            if (board[i][j] == CELL_ALIVE) {
                // A living cell with two or three living neighbors survives
                if (num_neighbors == 2 || num_neighbors == 3) {
                    temp_board[i][j] = CELL_ALIVE;
                }
                // Otherwise, the cell dies
                else {
                    temp_board[i][j] = CELL_DEAD;
                }
            } else {
                // A dead cell with exactly three living neighbors is born
                if (num_neighbors == 3) {
                    temp_board[i][j] = CELL_ALIVE;
                }
                // Otherwise, the cell remains dead
                else {
                    temp_board[i][j] = CELL_DEAD;
                }
            }
        }
    }

    // Copy the temporary board to the game board
    for (int i = 0; i < BOARD_WIDTH; i++) {
        for (int j = 0; j < BOARD_HEIGHT; j++) {
            board[i][j] = temp_board[i][j];
        }
    }
}

// Main function
int main() {
    // Initialize the game board
    init_board();

    // Print the initial game board
    print_board();

    // Update the game board until the user presses a key
    while (getchar() != EOF) {
        // Update the game board
        update_board();

        // Print the updated game board
        print_board();
    }

    return 0;
}