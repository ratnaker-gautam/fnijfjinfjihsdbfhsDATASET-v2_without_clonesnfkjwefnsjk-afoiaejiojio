//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: lively
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define BOARD_SIZE 3
#define PLAYER_X 'X'
#define PLAYER_O 'O'
#define EMPTY_SPACE '-'

int main() {
    char board[BOARD_SIZE][BOARD_SIZE] = {{EMPTY_SPACE, EMPTY_SPACE, EMPTY_SPACE},
                                 {EMPTY_SPACE, EMPTY_SPACE, EMPTY_SPACE},
                                 {EMPTY_SPACE, EMPTY_SPACE, EMPTY_SPACE}};

    int player = PLAYER_X;
    int game_status = 0;

    // Seed the random number generator
    srand(time(NULL));

    // Play until someone wins or it's a draw
    while (!game_status) {
        // Get the player's move
        int move = rand() % 9;

        // If the move is valid, make the move
        if (board[move / BOARD_SIZE][move % BOARD_SIZE] == EMPTY_SPACE) {
            board[move / BOARD_SIZE][move % BOARD_SIZE] = player;

            // Check if the player has won
            game_status = check_win(board, player);

            // If the player has not won, switch to the next player
            if (!game_status) {
                player = (player == PLAYER_X) ? PLAYER_O : PLAYER_X;
            }
        }
    }

    // Print the board
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }

    // Print the winner or draw message
    if (game_status == PLAYER_X) {
        printf("Player X wins!");
    } else if (game_status == PLAYER_O) {
        printf("Player O wins!");
    } else {
        printf("It's a draw!");
    }

    return 0;
}

int check_win(char board[][BOARD_SIZE], int player) {
    // Check rows
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[0][i] == board[1][i] && board[0][i] == board[2][i] && board[0][i] == player) {
            return 1;
        }
    }

    // Check columns
    for (int j = 0; j < BOARD_SIZE; j++) {
        if (board[j][0] == board[j][1] && board[j][0] == board[j][2] && board[j][0] == player) {
            return 1;
        }
    }

    // Check diagonals
    if (board[0][0] == board[1][1] && board[0][0] == board[2][2] && board[0][0] == player) {
        return 1;
    }

    // If there has not been a win, return 0
    return 0;
}