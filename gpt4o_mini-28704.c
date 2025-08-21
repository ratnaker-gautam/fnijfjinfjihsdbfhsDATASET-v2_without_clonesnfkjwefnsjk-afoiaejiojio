//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

#define PLAYER 'X'
#define AI 'O'
#define EMPTY ' '
#define SIZE 3

void printBoard(char board[SIZE][SIZE]) {
    printf("\nCurrent Board:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c", board[i][j]);
            if (j < SIZE - 1) printf(" | ");
        }
        printf("\n");
        if (i < SIZE - 1) {
            printf("---+---+---\n");
        }
    }
    printf("\n");
}

int isWinner(char board[SIZE][SIZE], char player) {
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player) return 1;  // Rows
        if (board[0][i] == player && board[1][i] == player && board[2][i] == player) return 1;  // Columns
    }
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player) return 1; // Diagonal \
    if (board[0][2] == player && board[1][1] == player && board[2][0] == player) return 1; // Diagonal /
    return 0;
}

int isFull(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (board[i][j] == EMPTY) return 0;
    return 1;
}

int minimax(char board[SIZE][SIZE], int depth, int isMax) {
    if (isWinner(board, AI)) return 10 - depth;    // AI wins
    if (isWinner(board, PLAYER)) return depth - 10; // Player wins
    if (isFull(board)) return 0;                    // Draw
    
    if (isMax) {
        int best = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = AI;
                    best = best > minimax(board, depth + 1, 0) ? best : minimax(board, depth + 1, 0);
                    board[i][j] = EMPTY;
                }
            }
        }
        return best;
    } else {
        int best = 1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = PLAYER;
                    best = best < minimax(board, depth + 1, 1) ? best : minimax(board, depth + 1, 1);
                    board[i][j] = EMPTY;
                }
            }
        }
        return best;
    }
}

void findBestMove(char board[SIZE][SIZE], int *bestRow, int *bestCol) {
    int bestValue = -1000;
    *bestRow = -1;
    *bestCol = -1;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = AI;
                int moveValue = minimax(board, 0, 0);
                board[i][j] = EMPTY;
                if (moveValue > bestValue) {
                    *bestRow = i;
                    *bestCol = j;
                    bestValue = moveValue;
                }
            }
        }
    }
}

void playGame() {
    char board[SIZE][SIZE] = {
        {EMPTY, EMPTY, EMPTY},
        {EMPTY, EMPTY, EMPTY},
        {EMPTY, EMPTY, EMPTY}
    };
    
    int row, col;
    while (1) {
        printBoard(board);

        // Player's Turn
        printf("Enter your move (row and column): ");
        scanf("%d %d", &row, &col);
        if (row < 0 || row >= SIZE || col < 0 || col >= SIZE || board[row][col] != EMPTY) {
            printf("Invalid move. Try again.\n");
            continue;
        }
        board[row][col] = PLAYER;
        
        if (isWinner(board, PLAYER)) {
            printBoard(board);
            printf("You win!\n");
            break;
        }
        if (isFull(board)) {
            printBoard(board);
            printf("It's a draw!\n");
            break;
        }
        
        // AI's Turn
        findBestMove(board, &row, &col);
        board[row][col] = AI;
        
        if (isWinner(board, AI)) {
            printBoard(board);
            printf("AI wins!\n");
            break;
        }
        if (isFull(board)) {
            printBoard(board);
            printf("It's a draw!\n");
            break;
        }
    }
}

int main() {
    playGame();
    return 0;
}