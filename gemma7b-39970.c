//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3

typedef enum CellState { EMPTY, PLAYER_ONE, PLAYER_TWO } CellState;

CellState board[BOARD_SIZE][BOARD_SIZE] = {{EMPTY, EMPTY, EMPTY},
    {EMPTY, EMPTY, EMPTY},
    {EMPTY, EMPTY, EMPTY}
};

int getAvailableMove() {
    for (int r = 0; r < BOARD_SIZE; r++) {
        for (int c = 0; c < BOARD_SIZE; c++) {
            if (board[r][c] == EMPTY) {
                return r * BOARD_SIZE + c;
            }
        }
    }

    return -1;
}

void makeMove(int move) {
    board[move / BOARD_SIZE][move % BOARD_SIZE] = PLAYER_ONE;
}

int checkWin() {
    // Check rows
    for (int r = 0; r < BOARD_SIZE; r++) {
        if (board[r][0] == board[r][1] && board[r][0] == board[r][2] && board[r][0] != EMPTY) {
            return board[r][0] - PLAYER_ONE;
        }
    }

    // Check columns
    for (int c = 0; c < BOARD_SIZE; c++) {
        if (board[0][c] == board[1][c] && board[0][c] == board[2][c] && board[0][c] != EMPTY) {
            return board[0][c] - PLAYER_ONE;
        }
    }

    // Check diagonals
    if (board[0][0] == board[1][1] && board[0][0] == board[2][2] && board[0][0] != EMPTY) {
        return board[0][0] - PLAYER_ONE;
    }

    // No winner
    return -1;
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Initialize the board
    for (int r = 0; r < BOARD_SIZE; r++) {
        for (int c = 0; c < BOARD_SIZE; c++) {
            board[r][c] = EMPTY;
        }
    }

    // Get the move of the player
    int move = getAvailableMove();

    // Make the move
    makeMove(move);

    // Check if the player won
    int winner = checkWin();

    // If the player won, print the winner
    if (winner != -1) {
        printf("Player %d won!", winner);
    } else {
        printf("It's a draw!");
    }

    return 0;
}