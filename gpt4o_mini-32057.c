//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define SIZE 3
#define EMPTY ' '
#define PLAYER 'X'
#define AI 'O'

void initializeBoard(char board[SIZE][SIZE]);
void printBoard(char board[SIZE][SIZE]);
bool isWinner(char board[SIZE][SIZE], char player);
bool isBoardFull(char board[SIZE][SIZE]);
int minimax(char board[SIZE][SIZE], int depth, bool isMaximizing);
void aiMove(char board[SIZE][SIZE]);
void playerMove(char board[SIZE][SIZE]);
void printGameOverMessage(char winner);

int main() {
    char board[SIZE][SIZE];
    char winner = EMPTY;
    initializeBoard(board);
    printf("\033[1;34mWelcome to Tic Tac Toe!\033[0m\n");

    while (true) {
        printBoard(board);
        playerMove(board);
        if (isWinner(board, PLAYER)) {
            winner = PLAYER;
            break;
        }
        if (isBoardFull(board)) {
            break;
        }
        aiMove(board);
        if (isWinner(board, AI)) {
            winner = AI;
            break;
        }
        if (isBoardFull(board)) {
            break;
        }
    }

    printBoard(board);
    printGameOverMessage(winner);
    return 0;
}

void initializeBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = EMPTY;
        }
    }
}

void printBoard(char board[SIZE][SIZE]) {
    printf("\n\033[1;32mBoard:\033[0m\n");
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

bool isWinner(char board[SIZE][SIZE], char player) {
    // Check rows and columns
    for (int i = 0; i < SIZE; i++) {
        if ((board[i][0] == player && board[i][1] == player && board[i][2] == player) ||
            (board[0][i] == player && board[1][i] == player && board[2][i] == player)) {
            return true;
        }
    }
    // Check diagonals
    if ((board[0][0] == player && board[1][1] == player && board[2][2] == player) ||
        (board[0][2] == player && board[1][1] == player && board[2][0] == player)) {
        return true;
    }
    return false;
}

bool isBoardFull(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (board[i][j] == EMPTY) return false;
    return true;
}

int minimax(char board[SIZE][SIZE], int depth, bool isMaximizing) {
    if (isWinner(board, AI)) return 10 - depth;
    if (isWinner(board, PLAYER)) return depth - 10;
    if (isBoardFull(board)) return 0;

    int bestScore = isMaximizing ? -1000 : 1000;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = isMaximizing ? AI : PLAYER;
                int score = minimax(board, depth + 1, !isMaximizing);
                board[i][j] = EMPTY;
                bestScore = isMaximizing ? (score > bestScore ? score : bestScore) 
                                          : (score < bestScore ? score : bestScore);
            }
        }
    }
    return bestScore;
}

void aiMove(char board[SIZE][SIZE]) {
    int bestScore = -1000;
    int move[2] = {-1, -1};

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = AI;
                int score = minimax(board, 0, false);
                board[i][j] = EMPTY;
                if (score > bestScore) {
                    bestScore = score;
                    move[0] = i;
                    move[1] = j;
                }
            }
        }
    }

    if (move[0] != -1 && move[1] != -1) {
        board[move[0]][move[1]] = AI;
        printf("\033[1;36mAI chooses: (%d, %d)\033[0m\n", move[0] + 1, move[1] + 1);
    }
}

void playerMove(char board[SIZE][SIZE]) {
    int row, col;
    while (true) {
        printf("\033[1;33mEnter your move (row and column): \033[0m");
        scanf("%d %d", &row, &col);
        if (row >= 1 && row <= SIZE && col >= 1 && col <= SIZE && board[row - 1][col - 1] == EMPTY) {
            board[row - 1][col - 1] = PLAYER;
            break;
        } else {
            printf("\033[1;31mInvalid move, try again!\033[0m\n");
        }
    }
}

void printGameOverMessage(char winner) {
    if (winner == PLAYER) {
        printf("\033[1;32mCongratulations! You win!\033[0m\n");
    } else if (winner == AI) {
        printf("\033[1;31mAI wins! Better luck next time!\033[0m\n");
    } else {
        printf("\033[1;33mIt's a draw!\033[0m\n");
    }
}