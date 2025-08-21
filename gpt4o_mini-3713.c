//GPT-4o-mini DATASET v1.0 Category: Table Game ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 6
#define COLS 7

void initializeBoard(char board[ROWS][COLS]);
void printBoard(char board[ROWS][COLS]);
int dropPiece(char board[ROWS][COLS], int column, char piece);
int isWinningMove(char board[ROWS][COLS], char piece);
int isBoardFull(char board[ROWS][COLS]);

int main() {
    char board[ROWS][COLS];
    initializeBoard(board);

    char player1 = 'X';
    char player2 = 'O';
    char currentPlayer = player1;
    int column = 0;
    int gameWon = 0;

    printf("Welcome to the Surprise Connect Four Game! Let's start!\n");

    while (!gameWon && !isBoardFull(board)) {
        printBoard(board);
        printf("Player %c, enter a column (0-%d): ", currentPlayer, COLS - 1);
        scanf("%d", &column);

        if (column < 0 || column >= COLS) {
            printf("Whoa! That's out of bounds! Please try again.\n");
            continue;
        }

        if (dropPiece(board, column, currentPlayer) == 0) {
            printf("Oops! That column is full! Choose another.\n");
            continue;
        }

        if (isWinningMove(board, currentPlayer)) {
            gameWon = 1;
            printBoard(board);
            printf("Congratulations! Player %c wins!\n", currentPlayer);
        }

        // Switch player
        currentPlayer = (currentPlayer == player1) ? player2 : player1;
    }

    if (!gameWon) {
        printBoard(board);
        printf("It’s a tie! No remaining moves!\n");
    }

    return 0;
}

void initializeBoard(char board[ROWS][COLS]) {
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            board[r][c] = '.';
        }
    }
}

void printBoard(char board[ROWS][COLS]) {
    printf("\n");
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            printf("%c ", board[r][c]);
        }
        printf("\n");
    }
    printf("\n");
}

int dropPiece(char board[ROWS][COLS], int column, char piece) {
    for (int r = ROWS - 1; r >= 0; r--) {
        if (board[r][column] == '.') {
            board[r][column] = piece;
            return 1; // Successful drop
        }
    }
    return 0; // Column is full
}

int isWinningMove(char board[ROWS][COLS], char piece) {
    // Check horizontal
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS - 3; c++) {
            if (board[r][c] == piece && board[r][c + 1] == piece && 
                board[r][c + 2] == piece && board[r][c + 3] == piece) {
                return 1;
            }
        }
    }

    // Check vertical
    for (int c = 0; c < COLS; c++) {
        for (int r = 0; r < ROWS - 3; r++) {
            if (board[r][c] == piece && board[r + 1][c] == piece && 
                board[r + 2][c] == piece && board[r + 3][c] == piece) {
                return 1;
            }
        }
    }

    // Check diagonal (bottom-left to top-right)
    for (int r = 3; r < ROWS; r++) {
        for (int c = 0; c < COLS - 3; c++) {
            if (board[r][c] == piece && board[r - 1][c + 1] == piece && 
                board[r - 2][c + 2] == piece && board[r - 3][c + 3] == piece) {
                return 1;
            }
        }
    }

    // Check diagonal (top-left to bottom-right)
    for (int r = 0; r < ROWS - 3; r++) {
        for (int c = 0; c < COLS - 3; c++) {
            if (board[r][c] == piece && board[r + 1][c + 1] == piece && 
                board[r + 2][c + 2] == piece && board[r + 3][c + 3] == piece) {
                return 1;
            }
        }
    }

    return 0;
}

int isBoardFull(char board[ROWS][COLS]) {
    for (int c = 0; c < COLS; c++) {
        if (board[0][c] == '.') {
            return 0; // At least one column is not full
        }
    }
    return 1; // The board is full
}