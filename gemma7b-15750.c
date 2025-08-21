//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3

// Define the game board
char board[BOARD_SIZE][BOARD_SIZE] = {
    {'1', '2', '3'},
    {'4', '5', '6'},
    {'7', '8', '9'}
};

// Define the winning conditions
int winning_conditions(char player) {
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

    // If all else fails, it's a draw
    return 0;
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Initialize the game board
    for (int r = 0; r < BOARD_SIZE; r++) {
        for (int c = 0; c < BOARD_SIZE; c++) {
            board[r][c] = ' ';
        }
    }

    // Determine the player's move
    int move = rand() % 9;

    // Make the player's move
    board[move / BOARD_SIZE][move % BOARD_SIZE] = 'X';

    // Check if the player has won
    if (winning_conditions('X') == 1) {
        printf("You have won!");
    } else if (winning_conditions('O') == 1) {
        printf("The computer has won!");
    } else {
        printf("It's a draw!");
    }

    return 0;
}