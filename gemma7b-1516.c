//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: interoperable
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define BOARD_SIZE 3
#define EMPTY_SPACE ' '
#define PLAYER_X 'X'
#define PLAYER_O 'O'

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

int isPlayerWon(char player) {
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

void placeMove(char player) {
    int move = rand() % 9;

    while (board[move / BOARD_SIZE][move % BOARD_SIZE] != EMPTY_SPACE) {
        move = rand() % 9;
    }

    board[move / BOARD_SIZE][move % BOARD_SIZE] = player;
}

int main() {
    char player = PLAYER_X;
    int gameWon = 0;

    // Initialize the board
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = EMPTY_SPACE;
        }
    }

    // Play the game until someone wins or the board is full
    while (!gameWon && !isBoardFull()) {
        placeMove(player);

        if (isPlayerWon(player)) {
            gameWon = 1;
        } else {
            player = PLAYER_O;
        }
    }

    // Print the winner or draw
    if (gameWon) {
        printf("Winner: %c\n", player);
    } else {
        printf("Draw\n");
    }

    return 0;
}