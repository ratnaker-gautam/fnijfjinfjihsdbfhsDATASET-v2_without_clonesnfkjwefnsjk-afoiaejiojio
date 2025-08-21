//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define EMPTY_SPACE 0
#define PLAYER_X 1
#define PLAYER_O 2

int board[BOARD_SIZE][BOARD_SIZE] = {{EMPTY_SPACE, EMPTY_SPACE, EMPTY_SPACE},
                              {EMPTY_SPACE, EMPTY_SPACE, EMPTY_SPACE},
                              {EMPTY_SPACE, EMPTY_SPACE, EMPTY_SPACE}};

int isBoardFull() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == EMPTY_SPACE) {
                return 0;
            }
        }
    }
    return 1;
}

int checkWin(int player) {
    // Check rows
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player) {
            return 1;
        }
    }

    // Check columns
    for (int j = 0; j < BOARD_SIZE; j++) {
        if (board[0][j] == player && board[1][j] == player && board[2][j] == player) {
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
    int player = PLAYER_X;
    int move = 0;

    // Seed the random number generator
    srand(time(NULL));

    // Play until someone wins or the board is full
    while (!checkWin(player) && !isBoardFull()) {
        // Get the move
        move = rand() % 9;

        // Make the move
        board[move / BOARD_SIZE][move % BOARD_SIZE] = player;

        // Switch players
        player = (player == PLAYER_X) ? PLAYER_O : PLAYER_X;
    }

    // Print the winner or draw
    if (checkWin(player) == 1) {
        printf("Player %d won!", player);
    } else if (isBoardFull() == 1) {
        printf("It's a draw!");
    }

    return 0;
}