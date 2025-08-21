//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3

char board[BOARD_SIZE][BOARD_SIZE] = {
    { ' ', ' ', ' ' },
    { ' ', ' ', ' ' },
    { ' ', ' ', ' ' }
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

int main() {
    char player = 'X';
    int game_round = 0;

    // Seed the random number generator
    srand(time(NULL));

    // Game loop
    while (!is_board_full() && game_round < 10) {
        // Get the player's move
        int move_x = rand() % BOARD_SIZE;
        int move_y = rand() % BOARD_SIZE;

        // Check if the move is valid
        if (board[move_x][move_y] != ' ') {
            continue;
        }

        // Make the move
        board[move_x][move_y] = player;

        // Increment the game round
        game_round++;
    }

    // Check if the player won or the board is full
    if (is_board_full()) {
        printf("It's a draw!\n");
    } else if (board[0][0] == player) {
        printf("Congratulations, %c, you won!\n", player);
    } else {
        printf("Sorry, %c, you lost.\n", player);
    }

    return 0;
}