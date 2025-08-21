//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: energetic
#include <stdlib.h>
#include <time.h>
#include <stdio.h>

#define BOARD_SIZE 3

char board[BOARD_SIZE][BOARD_SIZE] = {
    { '1', '2', '3' },
    { '4', '5', '6' },
    { '7', '8', '9' }
};

int is_board_full() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == ' ') {
                return 0;
            }
        }
    }

    return 1;
}

int has_player_won(char player) {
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

void place_piece(char player, int row, int column) {
    if (board[row][column] == ' ') {
        board[row][column] = player;
    }
}

int main() {
    char player = 'X';
    int game_won = 0;

    // Seed the random number generator
    srand(time(NULL));

    // Loop until the board is full or a player has won
    while (!game_won && !is_board_full()) {
        // Get the player's move
        int move_row = rand() % BOARD_SIZE;
        int move_column = rand() % BOARD_SIZE;

        // Place the piece
        place_piece(player, move_row, move_column);

        // Check if the player has won
        game_won = has_player_won(player);

        // Switch to the next player
        player = 'O' ^ player;
    }

    // Print the winner or draw
    if (game_won) {
        printf("Winner: %c!", player);
    } else {
        printf("Draw!");
    }

    return 0;
}