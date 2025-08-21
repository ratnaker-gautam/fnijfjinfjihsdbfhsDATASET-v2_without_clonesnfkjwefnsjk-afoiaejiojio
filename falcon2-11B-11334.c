//Falcon2-11B DATASET v1.0 Category: Checkers Game ; Style: surprised
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8
#define RED_PIECE 1
#define BLACK_PIECE -1

// Function to print the current state of the board
void printBoard(int board[BOARD_SIZE][BOARD_SIZE]) {
    int i, j;

    printf("\n\n");
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            printf("%2d ", board[i][j]);
        }
        printf("\n");
    }
    printf("\n\n");
}

// Function to check if a move is legal
int isLegalMove(int board[BOARD_SIZE][BOARD_SIZE], int fromX, int fromY, int toX, int toY) {
    // Check if the move is within the board
    if (fromX < 0 || fromX >= BOARD_SIZE || fromY < 0 || fromY >= BOARD_SIZE) {
        return 0;
    }
    if (toX < 0 || toX >= BOARD_SIZE || toY < 0 || toY >= BOARD_SIZE) {
        return 0;
    }

    // Check if the move is not a jump
    int jumpCount = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == BLACK_PIECE) {
                jumpCount++;
            }
        }
    }

    if (jumpCount > 0) {
        int fromPiece = board[fromX][fromY];
        int toPiece = board[toX][toY];

        // Check if the move is a jump
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                if (board[i][j] == BLACK_PIECE) {
                    int jumpCount = 0;
                    for (int k = 0; k < BOARD_SIZE; k++) {
                        for (int l = 0; l < BOARD_SIZE; l++) {
                            if (board[k][l] == fromPiece && (k == i || l == j)) {
                                jumpCount++;
                            }
                        }
                    }
                    if (jumpCount == 2) {
                        return 0;
                    }
                }
            }
        }
    }

    return 1;
}

// Function to make a move
void makeMove(int board[BOARD_SIZE][BOARD_SIZE], int fromX, int fromY, int toX, int toY) {
    // Check if the move is legal
    if (isLegalMove(board, fromX, fromY, toX, toY)) {
        // Update the board with the new piece position
        board[toX][toY] = RED_PIECE;

        // Remove the piece from the previous position
        board[fromX][fromY] = 0;

        // Print the updated board
        printBoard(board);
    }
}

int main() {
    // Create an empty board
    int board[BOARD_SIZE][BOARD_SIZE];

    // Print the initial state of the board
    printBoard(board);

    // Make a move
    makeMove(board, 2, 4, 3, 5);

    // Print the updated state of the board
    printBoard(board);

    return 0;
}