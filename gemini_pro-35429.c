//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Defines the board size and allows for easy adjustment.
#define BOARD_SIZE 20

// Represents the state of a cell on the board.
typedef enum {
    DEAD,
    ALIVE
} cell_state;

// Stores the game board.
cell_state board[BOARD_SIZE][BOARD_SIZE];

// Initializes the game board to random values.
void initialize_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = (rand() % 2) ? ALIVE : DEAD;
        }
    }
}

// Prints the current state of the board to the console.
void print_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c", board[i][j] == ALIVE ? 'X' : ' ');
        }
        printf("\n");
    }
}

// Counts the number of alive neighbors of a given cell.
int count_neighbors(int x, int y) {
    int count = 0;
    for (int i = x - 1; i <= x + 1; i++) {
        for (int j = y - 1; j <= y + 1; j++) {
            // Avoid counting the cell itself.
            if (i == x && j == y) {
                continue;
            }
            // Wrap around the edges of the board.
            int wrapped_i = (i + BOARD_SIZE) % BOARD_SIZE;
            int wrapped_j = (j + BOARD_SIZE) % BOARD_SIZE;
            if (board[wrapped_i][wrapped_j] == ALIVE) {
                count++;
            }
        }
    }
    return count;
}

// Updates the state of each cell based on the rules of the Game of Life.
void update_board() {
    cell_state next_board[BOARD_SIZE][BOARD_SIZE];
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            int neighbors = count_neighbors(i, j);
            // Apply the rules:
            // - Any live cell with fewer than two live neighbors dies.
            // - Any live cell with two or three live neighbors lives on.
            // - Any live cell with four or more live neighbors dies.
            // - Any dead cell with exactly three live neighbors becomes alive.
            if (board[i][j] == ALIVE) {
                if (neighbors < 2 || neighbors > 3) {
                    next_board[i][j] = DEAD;
                } else {
                    next_board[i][j] = ALIVE;
                }
            } else {
                if (neighbors == 3) {
                    next_board[i][j] = ALIVE;
                } else {
                    next_board[i][j] = DEAD;
                }
            }
        }
    }
    // Copy the next board to the current board.
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = next_board[i][j];
        }
    }
}

// Main game loop that iterates the board until the user presses a key.
int main() {
    // Initialize the random number generator.
    srand(time(NULL));

    // Initialize the game board.
    initialize_board();

    // Print the initial board state.
    printf("Initial board state:\n");
    print_board();

    // Main game loop.
    while (getchar() != '\n') {
        // Update the board state.
        update_board();

        // Print the new board state.
        printf("\nUpdated board state:\n");
        print_board();
    }

    return 0;
}