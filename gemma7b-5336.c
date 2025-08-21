//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3

int main() {
    int board[BOARD_SIZE][BOARD_SIZE] = {{0, 0, 0},
                                {0, 0, 0},
                                {0, 0, 0}};

    int player_turn = 1;
    int game_over = 0;

    // Seed the random number generator
    srand(time(NULL));

    // Play until someone wins or it's a draw
    while (!game_over) {
        // Get the player's move
        int move_x = rand() % BOARD_SIZE;
        int move_y = rand() % BOARD_SIZE;

        // If the move is valid, make the move
        if (board[move_x][move_y] == 0) {
            board[move_x][move_y] = player_turn;
            player_turn *= -1;
        }

        // Check if the player has won or if it's a draw
        game_over = check_win(board, player_turn) || draw(board);
    }

    // Print the final board
    print_board(board);

    // Announce the winner or draw
    if (game_over) {
        printf("Winner: Player %d\n", board[0][0] * -1);
    } else {
        printf("Draw\n");
    }

    return 0;
}

int check_win(int **board, int player_turn) {
    // Check if the player has won in a row
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[0][i] == player_turn && board[1][i] == player_turn && board[2][i] == player_turn) {
            return 1;
        }
    }

    // Check if the player has won in a column
    for (int j = 0; j < BOARD_SIZE; j++) {
        if (board[j][0] == player_turn && board[j][1] == player_turn && board[j][2] == player_turn) {
            return 1;
        }
    }

    // Check if the player has won in a diagonal
    if (board[0][0] == player_turn && board[1][1] == player_turn && board[2][2] == player_turn) {
        return 1;
    }

    // If the player has not won, return 0
    return 0;
}

int draw(int **board) {
    // Check if the board is full
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == 0) {
                return 0;
            }
        }
    }

    // If the board is full, return 1
    return 1;
}

void print_board(int **board) {
    // Print the board
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}