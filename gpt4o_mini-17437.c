//GPT-4o-mini DATASET v1.0 Category: Table Game ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 6
#define COLS 7

void initializeBoard(char board[ROWS][COLS]);
void printBoard(char board[ROWS][COLS]);
int dropPiece(char board[ROWS][COLS], int col, char piece);
int checkWin(char board[ROWS][COLS], char piece);
int isBoardFull(char board[ROWS][COLS]);

int main() {
    char board[ROWS][COLS];
    int column, currentPlayer = 0;
    char pieces[] = {'X', 'O'};

    initializeBoard(board);
    printf("Welcome to the Exciting Connect 4 Game!\n");
    printf("Player 1 (X) vs Player 2 (O)\n\n");
    printBoard(board);

    while (1) {
        printf("Player %d's turn (%c). Choose a column (0-%d): ", currentPlayer + 1, pieces[currentPlayer], COLS - 1);
        scanf("%d", &column);

        if (column < 0 || column >= COLS) {
            printf("Invalid column! Please select a column between 0 and %d.\n", COLS - 1);
            continue;
        }

        if (dropPiece(board, column, pieces[currentPlayer])) {
            printBoard(board);

            if (checkWin(board, pieces[currentPlayer])) {
                printf("Congratulations, Player %d! You have won with %c!\n", currentPlayer + 1, pieces[currentPlayer]);
                break;
            }
            
            if (isBoardFull(board)) {
                printf("It's a draw! The board is full.\n");
                break;
            }

            currentPlayer = (currentPlayer + 1) % 2; // Switch player
        } else {
            printf("Column %d is full! Try a different column.\n", column);
        }
    }

    printf("Thanks for playing! Bye!\n");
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

int dropPiece(char board[ROWS][COLS], int col, char piece) {
    for (int r = ROWS - 1; r >= 0; r--) {
        if (board[r][col] == '.') {
            board[r][col] = piece;
            return 1; // Piece dropped successfully
        }
    }
    return 0; // Column full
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
    for (int r = 0; r < ROWS - 3; r++) {
        for (int c = 0; c < COLS; c++) {
            if (board[r][c] == piece && board[r + 1][c] == piece && 
                board[r + 2][c] == piece && board[r + 3][c] == piece) {
                return 1;
            }
        }
    }

    // Check diagonal (positive slope)
    for (int r = 3; r < ROWS; r++) {
        for (int c = 0; c < COLS - 3; c++) {
            if (board[r][c] == piece && board[r - 1][c + 1] == piece && 
                board[r - 2][c + 2] == piece && board[r - 3][c + 3] == piece) {
                return 1;
            }
        }
    }

    // Check diagonal (negative slope)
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
    return 1; // All columns are full
}