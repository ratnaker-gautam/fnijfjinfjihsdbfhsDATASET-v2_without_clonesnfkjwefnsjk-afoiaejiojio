//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: shocked
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define BOARD_SIZE 3
#define MOVE_LIMIT 9

int board[BOARD_SIZE][BOARD_SIZE] = {{0, 0, 0},
                                {0, 0, 0},
                                {0, 0, 0}};

int is_board_full() {
    for (int r = 0; r < BOARD_SIZE; r++) {
        for (int c = 0; c < BOARD_SIZE; c++) {
            if (board[r][c] == 0) {
                return 0;
            }
        }
    }
    return 1;
}

int get_available_move() {
    for (int r = 0; r < BOARD_SIZE; r++) {
        for (int c = 0; c < BOARD_SIZE; c++) {
            if (board[r][c] == 0) {
                return r * BOARD_SIZE + c;
            }
        }
    }
    return -1;
}

int make_move(int move) {
    if (board[move / BOARD_SIZE][move % BOARD_SIZE] != 0) {
        return -1;
    }
    board[move / BOARD_SIZE][move % BOARD_SIZE] = 2;
    return 0;
}

int main() {
    int move_count = 0;
    int player = 1;

    // Initialize the board
    for (int r = 0; r < BOARD_SIZE; r++) {
        for (int c = 0; c < BOARD_SIZE; c++) {
            board[r][c] = 0;
        }
    }

    // Play until the board is full or a player wins
    while (!is_board_full() && move_count < MOVE_LIMIT) {
        // Get the available move
        int move = get_available_move();

        // Make the move
        if (make_move(move) == -1) {
            printf("Error making move.\n");
            return 1;
        }

        // Increment the move count and switch players
        move_count++;
        player = (player == 1) ? 2 : 1;
    }

    // Check if the board is full or a player won
    if (is_board_full()) {
        printf("It's a draw!\n");
    } else {
        printf("Player %d won!\n", player);
    }

    return 0;
}