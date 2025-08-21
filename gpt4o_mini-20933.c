//GPT-4o-mini DATASET v1.0 Category: Table Game ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define ROWS 6
#define COLS 7
#define EMPTY '.'
#define PLAYER1 'X'
#define PLAYER2 'O'

void initializeBoard(char board[ROWS][COLS]);
void printBoard(char board[ROWS][COLS]);
int dropPiece(char board[ROWS][COLS], int col, char piece);
int checkWin(char board[ROWS][COLS], char piece);
int checkDraw(char board[ROWS][COLS]);
int getPlayerMove(char player);
void announceWinner(char winner);
void playGame();

int main() {
    playGame();
    return 0;
}

void playGame() {
    char board[ROWS][COLS];
    int currentPlayer = 0;
    char players[2] = { PLAYER1, PLAYER2 };
    char winner = EMPTY;
    int moves = 0;

    initializeBoard(board);

    while (winner == EMPTY && moves < ROWS * COLS) {
        printBoard(board);

        int col = getPlayerMove(players[currentPlayer]);
        if (dropPiece(board, col, players[currentPlayer])) {
            moves++;
            if (checkWin(board, players[currentPlayer])) {
                winner = players[currentPlayer];
            }
            currentPlayer = (currentPlayer + 1) % 2;
        }
    }

    printBoard(board);
    announceWinner(winner);
}

void initializeBoard(char board[ROWS][COLS]) {
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            board[r][c] = EMPTY;
        }
    }
}

void printBoard(char board[ROWS][COLS]) {
    printf("\nCurrent Board:\n");
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            printf("%c ", board[r][c]);
        }
        printf("\n");
    }
    printf("0 1 2 3 4 5 6\n");
}

int dropPiece(char board[ROWS][COLS], int col, char piece) {
    if (col < 0 || col >= COLS) {
        printf("Invalid column. Please choose a number between 0 and 6.\n");
        return 0;
    }

    for (int r = ROWS - 1; r >= 0; r--) {
        if (board[r][col] == EMPTY) {
            board[r][col] = piece;
            return 1;
        }
    }
    printf("Column %d is full. Please choose another column.\n", col);
    return 0;
}

int checkWin(char board[ROWS][COLS], char piece) {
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

int checkDraw(char board[ROWS][COLS]) {
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            if (board[r][c] == EMPTY) {
                return 0;
            }
        }
    }
    return 1;
}

int getPlayerMove(char player) {
    int col;
    printf("Player %c, choose a column (0-6): ", player);
    scanf("%d", &col);
    return col;
}

void announceWinner(char winner) {
    if (winner != EMPTY) {
        printf("Congratulations! Player %c wins!\n", winner);
    } else {
        printf("It's a draw!\n");
    }
}