//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 20

// Function to generate a new board state given a current board state
void generate_new_state(int board[][BOARD_SIZE], int current_state) {
    int new_state = 0;
    int i, j;

    // Iterate over the board
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            // Check if the current cell is alive
            if (current_state & (1 << (i * BOARD_SIZE + j))) {
                // Check the 8 surrounding cells
                int surrounding_cells = 0;
                int x = i - 1;
                int y = j - 1;
                if (x >= 0 && y >= 0) {
                    surrounding_cells += board[x][y];
                }
                x = i - 1;
                y = j;
                if (x >= 0) {
                    surrounding_cells += board[x][y];
                }
                x = i - 1;
                y = j + 1;
                if (x >= 0 && y < BOARD_SIZE) {
                    surrounding_cells += board[x][y];
                }
                x = i;
                y = j - 1;
                if (y >= 0) {
                    surrounding_cells += board[x][y];
                }
                x = i;
                y = j + 1;
                if (y < BOARD_SIZE) {
                    surrounding_cells += board[x][y];
                }
                x = i + 1;
                y = j - 1;
                if (x < BOARD_SIZE && y >= 0) {
                    surrounding_cells += board[x][y];
                }
                x = i + 1;
                y = j;
                if (x < BOARD_SIZE) {
                    surrounding_cells += board[x][y];
                }
                x = i + 1;
                y = j + 1;
                if (x < BOARD_SIZE && y < BOARD_SIZE) {
                    surrounding_cells += board[x][y];
                }

                // Apply the rules of the Game of Life
                if (surrounding_cells == 2 || surrounding_cells == 3) {
                    new_state |= (1 << (i * BOARD_SIZE + j));
                }
            }
        }
    }

    // Set the new state
    current_state = new_state;
}

// Function to print the board
void print_board(int board[][BOARD_SIZE]) {
    int i, j;

    printf(" ");
    for (i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
    }
    printf("\n");

    for (i = 0; i < BOARD_SIZE; i++) {
        printf(" ");
        for (j = 0; j < BOARD_SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Generate a random initial state
    int board[BOARD_SIZE][BOARD_SIZE] = {0};
    srand(time(NULL));
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = rand() % 2;
        }
    }

    // Print the initial state
    printf("Initial state:\n");
    print_board(board);

    // Generate the next state
    int current_state = 0;
    for (int i = 0; i < 100; i++) {
        generate_new_state(board, current_state);

        // Print the current state
        printf("State %d:\n", i + 1);
        print_board(board);

        // Sleep for 1 second
        sleep(1);
    }

    return 0;
}