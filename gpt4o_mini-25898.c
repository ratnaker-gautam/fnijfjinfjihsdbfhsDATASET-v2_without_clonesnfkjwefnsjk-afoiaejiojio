//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: detailed
#include <stdio.h>
#include <stdlib.h>

#define PLAYER 'X'
#define AI 'O'
#define EMPTY ' '
#define SIZE 3

char board[SIZE][SIZE];
int movesLeft;

void initializeBoard() {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            board[i][j] = EMPTY;
    movesLeft = SIZE * SIZE;
}

void printBoard() {
    printf("\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf(" %c ", board[i][j]);
            if (j < SIZE - 1) printf("|");
        }
        printf("\n");
        if (i < SIZE - 1) {
            printf("---|---|---\n");
        }
    }
    printf("\n");
}

int evaluateBoard() {
    // Check rows and columns
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            if (board[i][0] == PLAYER) return -1; // Player wins
            if (board[i][0] == AI) return 1;      // AI wins
        }
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
            if (board[0][i] == PLAYER) return -1; // Player wins
            if (board[0][i] == AI) return 1;      // AI wins
        }
    }
    // Check diagonals
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        if (board[0][0] == PLAYER) return -1; // Player wins
        if (board[0][0] == AI) return 1;      // AI wins
    }
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        if (board[0][2] == PLAYER) return -1; // Player wins
        if (board[0][2] == AI) return 1;      // AI wins
    }
    return 0; // No winner
}

int minimax(int depth, int isMaximizing) {
    int score = evaluateBoard();
    if (score == 1) return score - depth; // AI wins
    if (score == -1) return score + depth; // Player wins
    if (movesLeft == 0) return 0; // Draw

    if (isMaximizing) {
        int bestValue = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = AI;
                    movesLeft--;
                    bestValue = (bestValue > minimax(depth + 1, 0)) ? bestValue : minimax(depth + 1, 0);
                    board[i][j] = EMPTY;
                    movesLeft++;
                }
            }
        }
        return bestValue;
    } else {
        int bestValue = 1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = PLAYER;
                    movesLeft--;
                    bestValue = (bestValue < minimax(depth + 1, 1)) ? bestValue : minimax(depth + 1, 1);
                    board[i][j] = EMPTY;
                    movesLeft++;
                }
            }
        }
        return bestValue;
    }
}

void aiMove() {
    int bestValue = -1000;
    int moveRow = -1, moveCol = -1;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = AI;
                movesLeft--;
                int moveValue = minimax(0, 0);
                board[i][j] = EMPTY;
                movesLeft++;
                if (moveValue > bestValue) {
                    moveRow = i;
                    moveCol = j;
                    bestValue = moveValue;
                }
            }
        }
    }

    if (moveRow != -1 && moveCol != -1) {
        board[moveRow][moveCol] = AI;
        movesLeft--;
    }
}

void playerMove() {
    int row, col;
    printf("Enter your move (row and column): ");
    scanf("%d %d", &row, &col);
    row--; col--; // Adjusting for 0-based index
    if (row >= 0 && row < SIZE && col >= 0 && col < SIZE && board[row][col] == EMPTY) {
        board[row][col] = PLAYER;
        movesLeft--;
    } else {
        printf("This move is not valid! Try again.\n");
        playerMove();
    }
}

int main() {
    initializeBoard();
    int gameStatus = 0;

    while (movesLeft > 0 && gameStatus == 0) {
        printBoard();
        playerMove();
        gameStatus = evaluateBoard();
        if (gameStatus != 0 || movesLeft == 0) break;

        aiMove();
        gameStatus = evaluateBoard();
    }

    printBoard();

    if (gameStatus == 1) {
        printf("AI wins!\n");
    } else if (gameStatus == -1) {
        printf("Player wins!\n");
    } else {
        printf("It's a draw!\n");
    }

    return 0;
}