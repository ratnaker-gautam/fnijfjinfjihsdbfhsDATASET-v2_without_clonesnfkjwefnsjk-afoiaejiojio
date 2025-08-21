//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: rigorous
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define BOARD_SIZE 3
#define EMPTY_CHAR ' '
#define PLAYER_CHAR 'X'
#define COMPUTER_CHAR 'O'

int board[BOARD_SIZE][BOARD_SIZE] = {
    {EMPTY_CHAR, EMPTY_CHAR, EMPTY_CHAR},
    {EMPTY_CHAR, EMPTY_CHAR, EMPTY_CHAR},
    {EMPTY_CHAR, EMPTY_CHAR, EMPTY_CHAR}
};

int isBoardFull() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == EMPTY_CHAR) {
                return 0;
            }
        }
    }

    return 1;
}

int isPlayerWin(char playerChar) {
    // Check rows
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i][0] == playerChar && board[i][1] == playerChar && board[i][2] == playerChar) {
            return 1;
        }
    }

    // Check columns
    for (int j = 0; j < BOARD_SIZE; j++) {
        if (board[0][j] == playerChar && board[1][j] == playerChar && board[2][j] == playerChar) {
            return 1;
        }
    }

    // Check diagonals
    if (board[0][0] == playerChar && board[1][1] == playerChar && board[2][2] == playerChar) {
        return 1;
    }

    if (board[0][2] == playerChar && board[1][1] == playerChar && board[2][0] == playerChar) {
        return 1;
    }

    return 0;
}

int main() {
    // Initialize the board
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = EMPTY_CHAR;
        }
    }

    // Play the game
    char currentPlayer = PLAYER_CHAR;
    int gameWon = 0;

    // Loop until the board is full or a player wins
    while (!isBoardFull() && !gameWon) {
        // Get the player's move
        int moveX = -1;
        int moveY = -1;

        // Validate the move
        while (moveX < 0 || moveX >= BOARD_SIZE || moveY < 0 || moveY >= BOARD_SIZE || board[moveX][moveY] != EMPTY_CHAR) {
            printf("Invalid move. Please try again: ");
            scanf("%d %d", &moveX, &moveY);
        }

        // Make the move
        board[moveX][moveY] = currentPlayer;

        // Check if the player has won
        gameWon = isPlayerWin(currentPlayer);

        // Switch to the next player
        currentPlayer = (currentPlayer == PLAYER_CHAR) ? COMPUTER_CHAR : PLAYER_CHAR;
    }

    // Print the winner or draw
    if (gameWon) {
        printf("Congratulations! %c won!", currentPlayer);
    } else {
        printf("It's a draw!");
    }

    return 0;
}