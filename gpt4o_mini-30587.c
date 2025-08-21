//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 3

char board[SIZE][SIZE];
char player = 'X';
char computer = 'O';

void initializeBoard();
void printBoard();
bool isBoardFull();
bool checkWin(char symbol);
void playerMove();
void computerMove();
int minimax(int depth, bool isMaximizing);
void getBestMove(int *bestRow, int *bestCol);

int main() {
    initializeBoard();
    printf("Welcome to Tic Tac Toe!\n");
    while (true) {
        printBoard();
        playerMove();
        if (checkWin(player)) {
            printBoard();
            printf("Player wins!\n");
            break;
        }
        if (isBoardFull()) {
            printBoard();
            printf("It's a tie!\n");
            break;
        }
        computerMove();
        if (checkWin(computer)) {
            printBoard();
            printf("Computer wins!\n");
            break;
        }
        if (isBoardFull()) {
            printBoard();
            printf("It's a tie!\n");
            break;
        }
    }
    return 0;
}

void initializeBoard() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = ' ';
        }
    }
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

bool isBoardFull() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == ' ') return false;
        }
    }
    return true;
}

bool checkWin(char symbol) {
    // Check rows and columns
    for (int i = 0; i < SIZE; i++) {
        if ((board[i][0] == symbol && board[i][1] == symbol && board[i][2] == symbol) ||
            (board[0][i] == symbol && board[1][i] == symbol && board[2][i] == symbol)) {
            return true;
        }
    }
    // Check diagonals
    if ((board[0][0] == symbol && board[1][1] == symbol && board[2][2] == symbol) ||
        (board[0][2] == symbol && board[1][1] == symbol && board[2][0] == symbol)) {
        return true;
    }
    return false;
}

void playerMove() {
    int row, col;
    while (true) {
        printf("Enter your move (row and column): ");
        scanf("%d %d", &row, &col);
        if (row >= 0 && row < SIZE && col >= 0 && col < SIZE && board[row][col] == ' ') {
            board[row][col] = player;
            break;
        } else {
            printf("This move is not valid. Try again.\n");
        }
    }
}

void computerMove() {
    int bestRow, bestCol;
    getBestMove(&bestRow, &bestCol);
    board[bestRow][bestCol] = computer;
    printf("Computer placed '%c' in position (%d, %d)\n", computer, bestRow, bestCol);
}

int minimax(int depth, bool isMaximizing) {
    if (checkWin(computer)) return 10 - depth;
    if (checkWin(player)) return depth - 10;
    if (isBoardFull()) return 0;

    if (isMaximizing) {
        int bestScore = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == ' ') {
                    board[i][j] = computer;
                    int score = minimax(depth + 1, false);
                    board[i][j] = ' ';
                    bestScore = (score > bestScore) ? score : bestScore;
                }
            }
        }
        return bestScore;
    } else {
        int bestScore = 1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == ' ') {
                    board[i][j] = player;
                    int score = minimax(depth + 1, true);
                    board[i][j] = ' ';
                    bestScore = (score < bestScore) ? score : bestScore;
                }
            }
        }
        return bestScore;
    }
}

void getBestMove(int *bestRow, int *bestCol) {
    int bestScore = -1000;
    *bestRow = -1;
    *bestCol = -1;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == ' ') {
                board[i][j] = computer;
                int score = minimax(0, false);
                board[i][j] = ' ';
                if (score > bestScore) {
                    bestScore = score;
                    *bestRow = i;
                    *bestCol = j;
                }
            }
        }
    }
}