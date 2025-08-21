//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define EMPTY ' '
#define PLAYER 'X'
#define AI 'O'

#define SIZE 3

void initializeBoard(char board[SIZE][SIZE]);
void printBoard(char board[SIZE][SIZE]);
int checkWinner(char board[SIZE][SIZE]);
int minimax(char board[SIZE][SIZE], int depth, int isMaximizing);
int isBoardFull(char board[SIZE][SIZE]);
void makeMove(char board[SIZE][SIZE], int row, int col, char player);
void getBestMove(char board[SIZE][SIZE], int *bestRow, int *bestCol);

int main() {
    char board[SIZE][SIZE];
    int row, col;
    int winner = 0;

    initializeBoard(board);
    printf("Welcome to Tic Tac Toe!\n");
    printf("You are Player X, and AI is Player O.\n");

    while (winner == 0) {
        printBoard(board);

        // Player's turn
        while (1) {
            printf("Enter your move (row and column): ");
            scanf("%d %d", &row, &col);
            if (row >= 0 && row < SIZE && col >= 0 && col < SIZE && board[row][col] == EMPTY) {
                makeMove(board, row, col, PLAYER);
                break;
            } else {
                printf("Invalid move. Try again.\n");
            }
        }

        winner = checkWinner(board);
        if (winner != 0) break;

        // AI's turn
        getBestMove(board, &row, &col);
        makeMove(board, row, col, AI);

        winner = checkWinner(board);
    }

    printBoard(board);
    if (winner == 1) {
        printf("Player X Wins!\n");
    } else if (winner == -1) {
        printf("Player O Wins!\n");
    } else {
        printf("It's a draw!\n");
    }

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
    printf("  0 1 2\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int checkWinner(char board[SIZE][SIZE]) {
    for (int row = 0; row < SIZE; row++) {
        if (board[row][0] != EMPTY && board[row][0] == board[row][1] && board[row][1] == board[row][2]) {
            return board[row][0] == PLAYER ? 1 : -1;
        }
    }

    for (int col = 0; col < SIZE; col++) {
        if (board[0][col] != EMPTY && board[0][col] == board[1][col] && board[1][col] == board[2][col]) {
            return board[0][col] == PLAYER ? 1 : -1;
        }
    }

    if (board[0][0] != EMPTY && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        return board[0][0] == PLAYER ? 1 : -1;
    }
    if (board[0][2] != EMPTY && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        return board[0][2] == PLAYER ? 1 : -1;
    }

    if (isBoardFull(board)) return 0; // It's a draw
    return -2; // No winner yet
}

int isBoardFull(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) return 0; // Not full
        }
    }
    return 1; // Full
}

void makeMove(char board[SIZE][SIZE], int row, int col, char player) {
    board[row][col] = player;
}

int minimax(char board[SIZE][SIZE], int depth, int isMaximizing) {
    int score = checkWinner(board);
    if (score != -2) return score;

    if (isMaximizing) {
        int bestScore = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = AI;
                    int moveScore = minimax(board, depth + 1, 0);
                    board[i][j] = EMPTY;
                    if (moveScore > bestScore) bestScore = moveScore;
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
                    int moveScore = minimax(board, depth + 1, 1);
                    board[i][j] = EMPTY;
                    if (moveScore < bestScore) bestScore = moveScore;
                }
            }
        }
        return bestScore;
    }
}

void getBestMove(char board[SIZE][SIZE], int *bestRow, int *bestCol) {
    int bestScore = -1000;
    *bestRow = -1;
    *bestCol = -1;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = AI; // Make the move
                int moveScore = minimax(board, 0, 0);
                board[i][j] = EMPTY; // Undo the move

                if (moveScore > bestScore) {
                    bestScore = moveScore;
                    *bestRow = i;
                    *bestCol = j;
                }
            }
        }
    }
}