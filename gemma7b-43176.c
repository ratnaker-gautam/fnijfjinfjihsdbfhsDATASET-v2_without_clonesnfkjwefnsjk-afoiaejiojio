//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define PLAYER_X 'X'
#define PLAYER_O 'O'
#define EMPTY_SPACE '-'

// Define the game board
char board[BOARD_SIZE][BOARD_SIZE] = {
    {EMPTY_SPACE, EMPTY_SPACE, EMPTY_SPACE},
    {EMPTY_SPACE, EMPTY_SPACE, EMPTY_SPACE},
    {EMPTY_SPACE, EMPTY_SPACE, EMPTY_SPACE}
};

// Define the game rules
int makeMove(char player, int row, int column) {
    if (board[row][column] != EMPTY_SPACE) {
        return 0;
    }

    board[row][column] = player;
    return 1;
}

// Define the winning conditions
int checkWin(char player) {
    // Check rows
    for (int row = 0; row < BOARD_SIZE; row++) {
        if (board[row][0] == player && board[row][1] == player && board[row][2] == player) {
            return 1;
        }
    }

    // Check columns
    for (int column = 0; column < BOARD_SIZE; column++) {
        if (board[0][column] == player && board[1][column] == player && board[2][column] == player) {
            return 1;
        }
    }

    // Check diagonals
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player) {
        return 1;
    }

    // If all moves have been made and there is no winner, it's a draw
    return 0;
}

int main() {
    // Initialize the game board
    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int column = 0; column < BOARD_SIZE; column++) {
            board[row][column] = EMPTY_SPACE;
        }
    }

    // Set up the players
    char player1 = PLAYER_X;
    char player2 = PLAYER_O;

    // Make the first move
    makeMove(player1, 1, 1);

    // Play the game
    while (!checkWin(player1) && !checkWin(player2)) {
        // Get the player's move
        int row = rand() % BOARD_SIZE;
        int column = rand() % BOARD_SIZE;

        // Make the move
        makeMove(player2, row, column);
    }

    // Check if the player won or it's a draw
    if (checkWin(player1)) {
        printf("Player 1 won!");
    } else if (checkWin(player2)) {
        printf("Player 2 won!");
    } else {
        printf("It's a draw!");
    }

    return 0;
}