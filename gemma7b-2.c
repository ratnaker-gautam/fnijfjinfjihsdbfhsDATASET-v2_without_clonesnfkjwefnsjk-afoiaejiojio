//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: real-life
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 3
#define EMPTY_SPACE ' '
#define PLAYER_X 'X'
#define PLAYER_O 'O'

int board[BOARD_SIZE][BOARD_SIZE] = {{EMPTY_SPACE, EMPTY_SPACE, EMPTY_SPACE},
                              {EMPTY_SPACE, EMPTY_SPACE, EMPTY_SPACE},
                              {EMPTY_SPACE, EMPTY_SPACE, EMPTY_SPACE}};

int is_board_full() {
    for (int r = 0; r < BOARD_SIZE; r++) {
        for (int c = 0; c < BOARD_SIZE; c++) {
            if (board[r][c] == EMPTY_SPACE) {
                return 0;
            }
        }
    }

    return 1;
}

int is_player_win(char player) {
    // Check rows
    for (int r = 0; r < BOARD_SIZE; r++) {
        if (board[r][0] == player && board[r][1] == player && board[r][2] == player) {
            return 1;
        }
    }

    // Check columns
    for (int c = 0; c < BOARD_SIZE; c++) {
        if (board[0][c] == player && board[1][c] == player && board[2][c] == player) {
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

int main() {
    char current_player = PLAYER_X;
    int game_loop = 1;

    // Initialize the board
    for (int r = 0; r < BOARD_SIZE; r++) {
        for (int c = 0; c < BOARD_SIZE; c++) {
            board[r][c] = EMPTY_SPACE;
        }
    }

    // Game loop
    while (game_loop) {
        // Get the player's move
        int move_row;
        int move_col;

        printf("Enter your move (row, column): ");
        scanf("%d %d", &move_row, &move_col);

        // Validate the move
        if (move_row < 0 || move_row >= BOARD_SIZE) {
            printf("Invalid move. Please try again.\n");
            continue;
        }

        if (move_col < 0 || move_col >= BOARD_SIZE) {
            printf("Invalid move. Please try again.\n");
            continue;
        }

        // Check if the move is valid
        if (board[move_row][move_col] != EMPTY_SPACE) {
            printf("Invalid move. Please try again.\n");
            continue;
        }

        // Make the move
        board[move_row][move_col] = current_player;

        // Check if the player has won
        if (is_player_win(current_player) == 1) {
            printf("You win! Congratulations!\n");
            game_loop = 0;
        }

        // Check if the board is full
        else if (is_board_full() == 1) {
            printf("It's a draw. No one won.\n");
            game_loop = 0;
        }

        // Switch to the next player
        current_player = (current_player == PLAYER_X) ? PLAYER_O : PLAYER_X;
    }

    return 0;
}