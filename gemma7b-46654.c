//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the tic tac toe board
char board[3][3] = {
    { '1', '2', '3' },
    { '4', '5', '6' },
    { '7', '8', '9' }
};

// Define the winning conditions
int winning_conditions(char player) {
    // Check rows
    for (int r = 0; r < 3; r++) {
        if (board[r][0] == board[r][1] && board[r][0] == board[r][2] && board[r][0] == player) {
            return 1;
        }
    }

    // Check columns
    for (int c = 0; c < 3; c++) {
        if (board[0][c] == board[1][c] && board[0][c] == board[2][c] && board[0][c] == player) {
            return 1;
        }
    }

    // Check diagonals
    if (board[0][0] == board[1][1] && board[0][0] == board[2][2] && board[0][0] == player) {
        return 1;
    }

    // If all conditions are met, return 0
    return 0;
}

int main() {
    // Initialize the game board
    board[0][0] = board[0][1] = board[0][2] = 'O';
    board[1][0] = board[1][1] = board[1][2] = 'X';
    board[2][0] = board[2][1] = board[2][2] = 'O';

    // Check if the player has won
    if (winning_conditions('X') == 1) {
        printf("X has won!");
    } else if (winning_conditions('O') == 1) {
        printf("O has won!");
    } else {
        printf("It's a draw!");
    }

    return 0;
}