//GPT-4o-mini DATASET v1.0 Category: Table Game ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define ROWS 6
#define COLS 7
#define EMPTY ' '
#define PLAYER1 'X'
#define PLAYER2 'O'

void initializeBoard(char board[ROWS][COLS]);
void printBoard(char board[ROWS][COLS]);
bool dropPiece(char board[ROWS][COLS], int col, char piece);
bool isWinningMove(char board[ROWS][COLS], char piece);
bool isFull(char board[ROWS][COLS]);
int getColumnChoice();
void playGame();

int main() {
    srand(time(NULL));
    playGame();
    return 0;
}

void initializeBoard(char board[ROWS][COLS]) {
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            board[r][c] = EMPTY;
        }
    }
}

void printBoard(char board[ROWS][COLS]) {
    printf("\n");
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            printf("| %c ", board[r][c]);
        }
        printf("|\n");
        printf("-----------------------------\n");
    }
    printf("  0   1   2   3   4   5   6  \n");
}

bool dropPiece(char board[ROWS][COLS], int col, char piece) {
    for (int r = ROWS - 1; r >= 0; r--) {
        if (board[r][col] == EMPTY) {
            board[r][col] = piece;
            return true;
        }
    }
    return false;
}

bool isWinningMove(char board[ROWS][COLS], char piece) {
    // Check horizontal
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS - 3; c++) {
            if (board[r][c] == piece && board[r][c + 1] == piece &&
                board[r][c + 2] == piece && board[r][c + 3] == piece) {
                return true;
            }
        }
    }

    // Check vertical
    for (int r = 0; r < ROWS - 3; r++) {
        for (int c = 0; c < COLS; c++) {
            if (board[r][c] == piece && board[r + 1][c] == piece &&
                board[r + 2][c] == piece && board[r + 3][c] == piece) {
                return true;
            }
        }
    }

    // Check diagonal (positive slope)
    for (int r = 3; r < ROWS; r++) {
        for (int c = 0; c < COLS - 3; c++) {
            if (board[r][c] == piece && board[r - 1][c + 1] == piece &&
                board[r - 2][c + 2] == piece && board[r - 3][c + 3] == piece) {
                return true;
            }
        }
    }

    // Check diagonal (negative slope)
    for (int r = 0; r < ROWS - 3; r++) {
        for (int c = 0; c < COLS - 3; c++) {
            if (board[r][c] == piece && board[r + 1][c + 1] == piece &&
                board[r + 2][c + 2] == piece && board[r + 3][c + 3] == piece) {
                return true;
            }
        }
    }

    return false;
}

bool isFull(char board[ROWS][COLS]) {
    for (int c = 0; c < COLS; c++) {
        if (board[0][c] == EMPTY) {
            return false;
        }
    }
    return true;
}

int getColumnChoice() {
    int col;
    printf("Choose a column (0-6): ");
    while (1) {
        scanf("%d", &col);
        if (col >= 0 && col < COLS) {
            return col;
        }
        printf("Invalid column. Choose again (0-6): ");
    }
}

void playGame() {
    char board[ROWS][COLS];
    initializeBoard(board);
    char currentPlayer = PLAYER1;

    while (true) {
        printBoard(board);
        int col = getColumnChoice();

        if (dropPiece(board, col, currentPlayer)) {
            if (isWinningMove(board, currentPlayer)) {
                printBoard(board);
                printf("Player %c wins!\n", currentPlayer);
                break;
            }
            if (isFull(board)) {
                printBoard(board);
                printf("The game is a draw!\n");
                break;
            }
            currentPlayer = (currentPlayer == PLAYER1) ? PLAYER2 : PLAYER1;
        } else {
            printf("Column %d is full! Try another one.\n", col);
        }
    }
}