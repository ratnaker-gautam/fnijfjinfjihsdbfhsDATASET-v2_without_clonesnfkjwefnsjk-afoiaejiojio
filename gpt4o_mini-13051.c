//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define PLAYER_X 'X'
#define PLAYER_O 'O'
#define EMPTY ' '

void initializeBoard(char board[3][3]) {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            board[i][j] = EMPTY;
}

void printBoard(char board[3][3]) {
    printf("\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf(" %c ", board[i][j]);
            if (j < 2) printf("|");
        }
        printf("\n");
        if (i < 2) printf("---+---+---\n");
    }
    printf("\n");
}

bool isWinningMove(char board[3][3], char player) {
    for (int i = 0; i < 3; i++)
        if ((board[i][0] == player && board[i][1] == player && board[i][2] == player) || 
            (board[0][i] == player && board[1][i] == player && board[2][i] == player))
            return true;
    if ((board[0][0] == player && board[1][1] == player && board[2][2] == player) ||
        (board[0][2] == player && board[1][1] == player && board[2][0] == player))
        return true;
    return false;
}

bool isDraw(char board[3][3]) {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] == EMPTY)
                return false;
    return true;
}

void makeMove(char board[3][3], int row, int col, char player) {
    board[row][col] = player;
}

void bestMove(char board[3][3], int *bestRow, int *bestCol) {
    int bestValue = -1000; // Start with a very low value
    *bestRow = -1;
    *bestCol = -1;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = PLAYER_O; // Try move
                if (isWinningMove(board, PLAYER_O)) {
                    *bestRow = i;
                    *bestCol = j;
                    board[i][j] = EMPTY; // Undo move
                    return; // Winning move found
                }
                board[i][j] = EMPTY; // Undo move
            }
        }
    }

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = PLAYER_X; // Try opponent's move
                if (isWinningMove(board, PLAYER_X)) {
                    *bestRow = i;
                    *bestCol = j;
                    board[i][j] = EMPTY; // Undo move
                    return; // Block opponent's winning move
                }
                board[i][j] = EMPTY; // Undo move
            }
        }
    }

    // Choose random available move
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] == EMPTY) {
                *bestRow = i;
                *bestCol = j;
                return;
            }
}

int main() {
    char board[3][3];
    initializeBoard(board);
    int row, col;
    int turn = 0; // 0 for X's turn, 1 for O's turn

    while (true) {
        printBoard(board);
        if (turn == 0) {
            printf("Player X, enter your move (row and column): ");
            scanf("%d %d", &row, &col);
            if (row < 0 || row > 2 || col < 0 || col > 2 || board[row][col] != EMPTY) {
                printf("Invalid move! Try again.\n");
                continue;
            }
            makeMove(board, row, col, PLAYER_X);
            if (isWinningMove(board, PLAYER_X)) {
                printBoard(board);
                printf("Player X wins!\n");
                break;
            }
            if (isDraw(board)) {
                printBoard(board);
                printf("It's a draw!\n");
                break;
            }
        } else { // AI's turn
            bestMove(board, &row, &col);
            makeMove(board, row, col, PLAYER_O);
            printf("AI O has made a move at (%d, %d)\n", row, col);
            if (isWinningMove(board, PLAYER_O)) {
                printBoard(board);
                printf("Player O wins!\n");
                break;
            }
            if (isDraw(board)) {
                printBoard(board);
                printf("It's a draw!\n");
                break;
            }
        }

        turn = 1 - turn; // Switch turns
    }
    return 0;
}