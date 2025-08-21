//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define EMPTY_SPACE ' '
#define PLAYER_X 'X'
#define PLAYER_O 'O'

int board[BOARD_SIZE][BOARD_SIZE] = {
    {EMPTY_SPACE, EMPTY_SPACE, EMPTY_SPACE},
    {EMPTY_SPACE, EMPTY_SPACE, EMPTY_SPACE},
    {EMPTY_SPACE, EMPTY_SPACE, EMPTY_SPACE}
};

void displayBoard() {
    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            printf("%c ", board[row][col]);
        }
        printf("\n");
    }
}

int isBoardFull() {
    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            if (board[row][col] == EMPTY_SPACE) {
                return 0;
            }
        }
    }
    return 1;
}

int hasPlayerWon(char player) {
    // Check rows
    for (int row = 0; row < BOARD_SIZE; row++) {
        if (board[row][0] == player && board[row][1] == player && board[row][2] == player) {
            return 1;
        }
    }

    // Check columns
    for (int col = 0; col < BOARD_SIZE; col++) {
        if (board[0][col] == player && board[1][col] == player && board[2][col] == player) {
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
    char currentPlayer = PLAYER_X;
    char winner = EMPTY_SPACE;

    // Seed the random number generator
    srand(time(NULL));

    // Play the game until someone wins or the board is full
    while (winner == EMPTY_SPACE && !isBoardFull()) {
        // Get the move of the current player
        int move = rand() % 9;

        // If the move is valid, make the move
        if (board[move / BOARD_SIZE][move % BOARD_SIZE] == EMPTY_SPACE) {
            board[move / BOARD_SIZE][move % BOARD_SIZE] = currentPlayer;
            currentPlayer = (currentPlayer == PLAYER_X) ? PLAYER_O : PLAYER_X;
        }
    }

    // Display the board
    displayBoard();

    // Check if the game has been won
    if (hasPlayerWon(currentPlayer) == 1) {
        winner = currentPlayer;
    } else {
        winner = "Draw";
    }

    // Print the winner
    printf("The winner is: %c\n", winner);

    return 0;
}