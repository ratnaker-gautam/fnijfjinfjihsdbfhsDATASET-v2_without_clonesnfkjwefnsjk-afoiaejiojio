//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 10

void print_board(int board[][BOARD_SIZE]) {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            printf("%2d ", board[i][j]);
        }
        printf("\n");
    }
}

void update_board(int board[][BOARD_SIZE]) {
    int i, j;
    int neighbors = 0;
    int new_cell_value = 0;

    // Iterate through each cell in the board
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            // Count the number of live neighbors
            neighbors = 0;
            if (i > 0 && board[i - 1][j] == 1) {
                neighbors++;
            }
            if (i < BOARD_SIZE - 1 && board[i + 1][j] == 1) {
                neighbors++;
            }
            if (j > 0 && board[i][j - 1] == 1) {
                neighbors++;
            }
            if (j < BOARD_SIZE - 1 && board[i][j + 1] == 1) {
                neighbors++;
            }

            // Determine the new cell value based on the number of neighbors
            if (board[i][j] == 1 && (neighbors == 2 || neighbors == 3)) {
                new_cell_value = 1;
            } else if (board[i][j] == 0 && neighbors == 3) {
                new_cell_value = 1;
            }

            // Update the board with the new cell value
            board[i][j] = new_cell_value;
        }
    }
}

int main() {
    int board[BOARD_SIZE][BOARD_SIZE];

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = rand() % 2 == 0? 1 : 0;
        }
    }

    printf("Initial Board:\n");
    print_board(board);

    for (int i = 0; i < 10; i++) {
        update_board(board);

        printf("\nGeneration %d:\n", i + 1);
        print_board(board);
    }

    return 0;
}