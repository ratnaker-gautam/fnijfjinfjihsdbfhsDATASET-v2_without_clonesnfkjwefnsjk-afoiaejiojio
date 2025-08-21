//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: active
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define BOARD_SIZE 3

int main() {
    int board[BOARD_SIZE][BOARD_SIZE] = {{0, 0, 0},
                                 {0, 0, 0},
                                 {0, 0, 0}};

    int player = 1;
    int move_count = 0;

    // Seed the random number generator
    srand(time(NULL));

    // Game loop
    while (!board[2][2] && move_count < 9) {
        // Get the player's move
        int move_x = rand() % BOARD_SIZE;
        int move_y = rand() % BOARD_SIZE;

        // Check if the move is valid
        if (board[move_x][move_y] == 0) {
            // Make the move
            board[move_x][move_y] = player;

            // Increment the move count
            move_count++;

            // Check if the player has won
            if (check_win(board, player)) {
                // Player has won
                printf("Player %d has won!\n", player);
                break;
            }
        }
    }

    // Game over
    if (move_count == 9) {
        printf("It's a draw!\n");
    }

    return 0;
}

int check_win(int **board, int player) {
    // Check rows
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[0][i] == player && board[1][i] == player && board[2][i] == player) {
            return 1;
        }
    }

    // Check columns
    for (int j = 0; j < BOARD_SIZE; j++) {
        if (board[j][0] == player && board[j][1] == player && board[j][2] == player) {
            return 1;
        }
    }

    // Check diagonals
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player) {
        return 1;
    }

    if (board[0][2] == player && board[1][1] == player && board[2][0] == player) {
        return 1;
    }

    return 0;
}