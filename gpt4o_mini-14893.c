//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 3

void initBoard(char board[SIZE][SIZE]);
void printBoard(char board[SIZE][SIZE]);
bool isGameOver(char board[SIZE][SIZE], char *winner);
bool isBoardFull(char board[SIZE][SIZE]);
void playerMove(char board[SIZE][SIZE]);
void aiMove(char board[SIZE][SIZE]);
int evaluate(char board[SIZE][SIZE]);
int minimax(char board[SIZE][SIZE], int depth, bool isMaximizing);
void getBestMove(char board[SIZE][SIZE], int *bestRow, int *bestCol);

int main() {
    char board[SIZE][SIZE];
    char winner = ' ';
    initBoard(board);
    
    printf("Welcome to Tic Tac Toe!\n");

    while (true) {
        printBoard(board);
        playerMove(board);
        if (isGameOver(board, &winner)) break;

        aiMove(board);
        if (isGameOver(board, &winner)) break;
    }

    printBoard(board);
    if (winner != ' ') {
        printf("The winner is: %c\n", winner);
    } else {
        printf("It's a draw!\n");
    }

    return 0;
}

void initBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = ' ';
        }
    }
}

void printBoard(char board[SIZE][SIZE]) {
    printf("\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf(" %c ", board[i][j]);
            if (j < SIZE - 1) printf("|");
        }
        printf("\n");
        if (i < SIZE - 1) printf("---+---+---\n");
    }
    printf("\n");
}

bool isGameOver(char board[SIZE][SIZE], char *winner) {
    // Check rows and columns
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != ' ') {
            *winner = board[i][0];
            return true;
        }
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[0][i] != ' ') {
            *winner = board[0][i];
            return true;
        }
    }
    // Check diagonals
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != ' ') {
        *winner = board[0][0];
        return true;
    }
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != ' ') {
        *winner = board[0][2];
        return true;
    }
    return false;
}

bool isBoardFull(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == ' ') return false;
        }
    }
    return true;
}

void playerMove(char board[SIZE][SIZE]) {
    int row, col;
    while (1) {
        printf("Enter your move (row and column): ");
        scanf("%d %d", &row, &col);
        if (row >= 0 && row < SIZE && col >= 0 && col < SIZE && board[row][col] == ' ') {
            board[row][col] = 'X';
            break;
        } else {
            printf("Invalid move, try again.\n");
        }
    }
}

void aiMove(char board[SIZE][SIZE]) {
    int bestRow, bestCol;
    getBestMove(board, &bestRow, &bestCol);
    board[bestRow][bestCol] = 'O';
}

int evaluate(char board[SIZE][SIZE]) {
    char winner;
    if (isGameOver(board, &winner)) {
        if (winner == 'X') return -10;
        else if (winner == 'O') return 10;
    }
    return 0;
}

int minimax(char board[SIZE][SIZE], int depth, bool isMaximizing) {
    int score = evaluate(board);
    
    if (score == 10) return score - depth;
    if (score == -10) return score + depth;
    if (isBoardFull(board)) return 0;

    if (isMaximizing) {
        int bestVal = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == ' ') {
                    board[i][j] = 'O';
                    bestVal = bestVal > minimax(board, depth + 1, false) ? bestVal : minimax(board, depth + 1, false);
                    board[i][j] = ' ';
                }
            }
        }
        return bestVal;
    } else {
        int bestVal = 1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == ' ') {
                    board[i][j] = 'X';
                    bestVal = bestVal < minimax(board, depth + 1, true) ? bestVal : minimax(board, depth + 1, true);
                    board[i][j] = ' ';
                }
            }
        }
        return bestVal;
    }
}

void getBestMove(char board[SIZE][SIZE], int *bestRow, int *bestCol) {
    int bestVal = -1000;
    *bestRow = -1;
    *bestCol = -1;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == ' ') {
                board[i][j] = 'O';
                int moveVal = minimax(board, 0, false);
                board[i][j] = ' ';
                if (moveVal > bestVal) {
                    *bestRow = i;
                    *bestCol = j;
                    bestVal = moveVal;
                }
            }
        }
    }
}