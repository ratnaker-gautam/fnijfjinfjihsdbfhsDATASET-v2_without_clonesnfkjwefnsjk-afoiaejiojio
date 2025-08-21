//GPT-4o-mini DATASET v1.0 Category: Table Game ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 6
#define COLS 7
#define EMPTY ' '
#define PLAYER_1 'X'
#define PLAYER_2 'O'

char board[ROWS][COLS];

void initializeBoard();
void printBoard();
int dropDisc(int column, char disc);
int checkWin(char disc);
int checkFull();

int main() {
    int column, currentPlayer = 1;
    char disc;
    
    initializeBoard();
    
    while (1) {
        printBoard();
        
        if (currentPlayer == 1) {
            disc = PLAYER_1;
            printf("Player 1 (X), choose a column (0-6): ");
        } else {
            disc = PLAYER_2;
            printf("Player 2 (O), choose a column (0-6): ");
        }
        
        scanf("%d", &column);
        
        if (column < 0 || column >= COLS || dropDisc(column, disc) == -1) {
            printf("Column is full or invalid. Try again.\n");
            continue;
        }

        if (checkWin(disc)) {
            printBoard();
            printf("Player %d wins!\n", currentPlayer);
            break;
        }

        if (checkFull()) {
            printBoard();
            printf("The game is a draw!\n");
            break;
        }

        currentPlayer = (currentPlayer == 1) ? 2 : 1; // switch players
    }
    
    return 0;
}

void initializeBoard() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = EMPTY;
        }
    }
}

void printBoard() {
    printf("\n");
    for (int i = ROWS - 1; i >= 0; i--) {
        for (int j = 0; j < COLS; j++) {
            printf("| %c ", board[i][j]);
        }
        printf("|\n");
        printf("-----------------------------\n");
    }
    printf("  0   1   2   3   4   5   6\n\n");
}

int dropDisc(int column, char disc) {
    for (int i = 0; i < ROWS; i++) {
        if (board[i][column] == EMPTY) {
            board[i][column] = disc;
            return 0; // Successfully added
        }
    }
    return -1; // Column full
}

int checkWin(char disc) {
    // Check horizontal
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS - 3; c++) {
            if (board[r][c] == disc && board[r][c + 1] == disc &&
                board[r][c + 2] == disc && board[r][c + 3] == disc) {
                return 1;
            }
        }
    }

    // Check vertical
    for (int c = 0; c < COLS; c++) {
        for (int r = 0; r < ROWS - 3; r++) {
            if (board[r][c] == disc && board[r + 1][c] == disc &&
                board[r + 2][c] == disc && board[r + 3][c] == disc) {
                return 1;
            }
        }
    }

    // Check diagonal (bottom-left to top-right)
    for (int r = 3; r < ROWS; r++) {
        for (int c = 0; c < COLS - 3; c++) {
            if (board[r][c] == disc && board[r - 1][c + 1] == disc &&
                board[r - 2][c + 2] == disc && board[r - 3][c + 3] == disc) {
                return 1;
            }
        }
    }

    // Check diagonal (top-left to bottom-right)
    for (int r = 0; r < ROWS - 3; r++) {
        for (int c = 0; c < COLS - 3; c++) {
            if (board[r][c] == disc && board[r + 1][c + 1] == disc &&
                board[r + 2][c + 2] == disc && board[r + 3][c + 3] == disc) {
                return 1;
            }
        }
    }

    return 0; // No win
}

int checkFull() {
    for (int i = 0; i < COLS; i++) {
        if (board[ROWS - 1][i] == EMPTY) {
            return 0; // There is still space
        }
    }
    return 1; // Board is full
}