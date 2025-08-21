//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define PLAYER 'X'
#define AI 'O'
#define EMPTY ' '
#define SIZE 3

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

bool isFull(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (board[i][j] == EMPTY) return false;
    return true;
}

bool checkWin(char board[SIZE][SIZE], char player) {
    for (int i = 0; i < SIZE; i++)
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player) return true;
    for (int j = 0; j < SIZE; j++)
        if (board[0][j] == player && board[1][j] == player && board[2][j] == player) return true;
    
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player) return true;
    if (board[0][2] == player && board[1][1] == player && board[2][0] == player) return true;
    
    return false;
}

void playerMove(char board[SIZE][SIZE]) {
    int row, col;
    while (true) {
        printf("Enter your move (row and column): ");
        scanf("%d %d", &row, &col);
        if (row >= 0 && row < SIZE && col >= 0 && col < SIZE && board[row][col] == EMPTY) {
            board[row][col] = PLAYER;
            break;
        } else {
            printf("Invalid move. Try again.\n");
        }
    }
}

int minimax(char board[SIZE][SIZE], bool isMaximizing) {
    if (checkWin(board, AI)) return 1;
    if (checkWin(board, PLAYER)) return -1;
    if (isFull(board)) return 0;

    if (isMaximizing) {
        int bestScore = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = AI;
                    int score = minimax(board, false);
                    board[i][j] = EMPTY;
                    if (score > bestScore) bestScore = score;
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
                    int score = minimax(board, true);
                    board[i][j] = EMPTY;
                    if (score < bestScore) bestScore = score;
                }
            }
        }
        return bestScore;
    }
}

void aiMove(char board[SIZE][SIZE]) {
    int bestScore = -1000;
    int moveRow = -1;
    int moveCol = -1;
    
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = AI;
                int score = minimax(board, false);
                board[i][j] = EMPTY;
                if (score > bestScore) {
                    bestScore = score;
                    moveRow = i;
                    moveCol = j;
                }
            }
        }
    }
    
    board[moveRow][moveCol] = AI;
}

void playGame() {
    char board[SIZE][SIZE] = {
        {EMPTY, EMPTY, EMPTY},
        {EMPTY, EMPTY, EMPTY},
        {EMPTY, EMPTY, EMPTY}
    };
    
    printf("Welcome to Tic Tac Toe!\n");
    printBoard(board);
    
    while (true) {
        playerMove(board);
        printBoard(board);
        if (checkWin(board, PLAYER)) {
            printf("Congratulations! You win!\n");
            break;
        }
        if (isFull(board)) {
            printf("It's a tie!\n");
            break;
        }

        aiMove(board);
        printBoard(board);
        if (checkWin(board, AI)) {
            printf("AI wins! Better luck next time.\n");
            break;
        }
        if (isFull(board)) {
            printf("It's a tie!\n");
            break;
        }
    }
}

int main() {
    playGame();
    return 0;
}