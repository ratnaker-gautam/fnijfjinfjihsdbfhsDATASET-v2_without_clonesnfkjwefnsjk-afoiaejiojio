//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define PLAYER_X 'X'
#define PLAYER_O 'O'

int main() {
    char board[BOARD_SIZE][BOARD_SIZE] = {{0, 0, 0},
                                {0, 0, 0},
                                {0, 0, 0}};

    int player = PLAYER_X;
    int game_status = 0;

    // Seed the random number generator
    srand(time(NULL));

    // Play until someone wins or it's a draw
    while (!game_status) {
        // Get the player's move
        int move_x = rand() % BOARD_SIZE;
        int move_y = rand() % BOARD_SIZE;

        // Check if the move is valid
        if (board[move_x][move_y] == 0) {
            // Make the move
            board[move_x][move_y] = player;

            // Check if the player has won
            game_status = check_win(board, player);

            // If the player has not won, switch to the next player
            if (!game_status) {
                player = (player == PLAYER_X) ? PLAYER_O : PLAYER_X;
            }
        }
    }

    // Print the board
    print_board(board);

    // Announce the winner or draw
    if (game_status == 1) {
        printf("Player %c has won!\n", player);
    } else if (game_status == 2) {
        printf("It's a draw.\n");
    }

    return 0;
}

int check_win(char **board, int player) {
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

    // If all rows, columns, and diagonals have been checked and there has not been a winner, it's a draw
    return 2;
}

void print_board(char **board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}