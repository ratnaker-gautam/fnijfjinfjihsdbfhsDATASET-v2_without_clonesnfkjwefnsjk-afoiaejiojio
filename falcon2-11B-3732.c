//Falcon2-11B DATASET v1.0 Category: Checkers Game ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

int main() {
    // Create a two-dimensional array to represent the game board
    int board[8][8] = {
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0}
    };

    // Define a function to print the current state of the game board
    void printBoard(int board[8][8]) {
        for (int i = 0; i < 8; i++) {
            for (int j = 0; j < 8; j++) {
                printf("%2d ", board[i][j]);
            }
            printf("\n");
        }
    }

    // Define a function to check if a move is valid
    bool isValidMove(int board[8][8], int row, int col) {
        // Check if the move is within the bounds of the board
        if (row < 0 || row >= 8 || col < 0 || col >= 8) {
            return false;
        }

        // Check if the move would result in a capture
        if (board[row][col] == 1) {
            for (int i = 0; i < 8; i++) {
                if (board[row][i] == 1) {
                    for (int j = 0; j < 8; j++) {
                        if (board[i][j] == 0) {
                            board[i][j] = 1;
                            return true;
                        }
                    }
                }
            }
        }

        // Check if the move would result in a jump
        for (int i = 0; i < 8; i++) {
            if (board[row][i] == 0) {
                for (int j = 0; j < 8; j++) {
                    if (board[i][j] == 0) {
                        board[row][col] = 1;
                        board[i][j] = 0;
                        return true;
                    }
                }
            }
        }

        return false;
    }

    // Define a function to determine if the game is over
    bool isGameOver(int board[8][8]) {
        for (int i = 0; i < 8; i++) {
            for (int j = 0; j < 8; j++) {
                if (board[i][j] == 1) {
                    for (int k = 0; k < 8; k++) {
                        if (board[k][j] == 0) {
                            return false;
                        }
                    }
                    for (int k = 0; k < 8; k++) {
                        if (board[i][k] == 0) {
                            return false;
                        }
                    }
                    return true;
                }
            }
        }
        return false;
    }

    // Main game loop
    while (!isGameOver(board)) {
        // Prompt the user for their move
        int row, col;
        printf("Enter row and column of the piece to move (e.g. 1 4): ");
        scanf("%d %d", &row, &col);

        // Check if the move is valid
        if (isValidMove(board, row, col)) {
            // Make the move
            board[row][col] = 1;

            // Check if the move resulted in a capture
            if (isValidMove(board, row, col)) {
                printf("Capture!\n");
            } else {
                printf("Move successful.\n");
            }
        } else {
            printf("Invalid move.\n");
        }

        // Print the current state of the board
        printBoard(board);

        // Check if the game is over
        if (isGameOver(board)) {
            break;
        }
    }

    // Print the final state of the board
    printBoard(board);

    return 0;
}