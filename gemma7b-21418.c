//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3

int main() {
    // Initialize the game board
    int board[BOARD_SIZE][BOARD_SIZE] = { { 0, 0, 0 },
                                { 0, 0, 0 },
                                { 0, 0, 0 } };

    // Seed the random number generator
    srand(time(NULL));

    // Player's turn
    int player_turn = 1;

    // Game loop
    while (!game_over(board) && player_turn) {
        // Get the player's move
        int move_row, move_col;
        get_move(&move_row, &move_col);

        // Place the player's mark on the board
        board[move_row][move_col] = player_turn;

        // Switch turns
        player_turn *= -1;
    }

    // Check if the game is over
    if (game_over(board)) {
        // The player who won
        int winner = winner_determination(board);

        // Print the winner
        printf("Winner: Player %d\n", winner);
    } else {
        // It's a draw
        printf("Draw\n");
    }

    return 0;
}

int game_over(int **board) {
    // Check if the player has won
    if (winner_determination(board) != 0) {
        return 1;
    }

    // Check if the board is full
    for (int r = 0; r < BOARD_SIZE; r++) {
        for (int c = 0; c < BOARD_SIZE; c++) {
            if (board[r][c] == 0) {
                return 0;
            }
        }
    }

    // The game is over
    return 1;
}

int winner_determination(int **board) {
    // Check rows
    for (int r = 0; r < BOARD_SIZE; r++) {
        if (board[r][0] == board[r][1] && board[r][0] == board[r][2] && board[r][0] != 0) {
            return board[r][0];
        }
    }

    // Check columns
    for (int c = 0; c < BOARD_SIZE; c++) {
        if (board[0][c] == board[1][c] && board[0][c] == board[2][c] && board[0][c] != 0) {
            return board[0][c];
        }
    }

    // Check diagonals
    if (board[0][0] == board[1][1] && board[0][0] == board[2][2] && board[0][0] != 0) {
        return board[0][0];
    }

    // No winner
    return 0;
}

void get_move(int *move_row, int *move_col) {
    // Get the move row and column from the player
    printf("Enter your move (row, column): ");
    scanf("%d %d", move_row, move_col);
}