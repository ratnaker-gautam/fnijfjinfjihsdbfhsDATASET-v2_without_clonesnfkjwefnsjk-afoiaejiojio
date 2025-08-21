//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define SIZE 3
#define PLAYER 'O'
#define AI 'X'
#define EMPTY ' '

char board[SIZE][SIZE];

void initializeBoard() {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            board[i][j] = EMPTY;
}

void printBoard() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++)
            printf(" %c ", board[i][j]);
        printf("\n");
    }
}

int isWinner(char player) {
    for (int i = 0; i < SIZE; i++)
        if ((board[i][0] == player && board[i][1] == player && board[i][2] == player) ||
            (board[0][i] == player && board[1][i] == player && board[2][i] == player))
            return 1;

    if ((board[0][0] == player && board[1][1] == player && board[2][2] == player) ||
        (board[0][2] == player && board[1][1] == player && board[2][0] == player))
        return 1;

    return 0;
}

int isBoardFull() {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (board[i][j] == EMPTY)
                return 0;
    return 1;
}

void playerMove() {
    int x, y;
    while (1) {
        printf("Enter your move (row and column): ");
        scanf("%d %d", &x, &y);
        if (x >= 0 && x < SIZE && y >= 0 && y < SIZE && board[x][y] == EMPTY) {
            board[x][y] = PLAYER;
            break;
        } else {
            printf("Invalid move, try again!\n");
        }
    }
}

int minimax(int depth, int isMax) {
    if (isWinner(AI)) return 10 - depth;
    if (isWinner(PLAYER)) return depth - 10;
    if (isBoardFull()) return 0;

    if (isMax) {
        int bestScore = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = AI;
                    int score = minimax(depth + 1, 0);
                    board[i][j] = EMPTY;
                    if (score > bestScore)
                        bestScore = score;
                }
            }
        }
        return bestScore;
    } else {
        int bestScore = 1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = PLAYER;
                    int score = minimax(depth + 1, 1);
                    board[i][j] = EMPTY;
                    if (score < bestScore)
                        bestScore = score;
                }
            }
        }
        return bestScore;
    }
}

void aiMove() {
    int bestValue = -1000;
    int moveX = -1, moveY = -1;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = AI;
                int moveValue = minimax(0, 0);
                board[i][j] = EMPTY;
                if (moveValue > bestValue) {
                    moveX = i;
                    moveY = j;
                    bestValue = moveValue;
                }
            }
        }
    }
    board[moveX][moveY] = AI;
}

int main() {
    initializeBoard();
    
    while (1) {
        printBoard();
        playerMove();
        if (isWinner(PLAYER)) {
            printBoard();
            printf("Player wins!\n");
            break;
        }
        if (isBoardFull()) {
            printBoard();
            printf("It's a draw!\n");
            break;
        }

        aiMove();
        if (isWinner(AI)) {
            printBoard();
            printf("AI wins!\n");
            break;
        }
        if (isBoardFull()) {
            printBoard();
            printf("It's a draw!\n");
            break;
        }
    }

    return 0;
}