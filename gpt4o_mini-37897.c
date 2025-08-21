//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 3

char board[SIZE][SIZE];
char player = 'X';
char ai = 'O';

// Function prototypes
void initializeBoard();
void printBoard();
bool isBoardFull();
bool checkWin(char mark);
void playerMove();
void aiMove();
int minimax(int depth, bool isMaximizing);
int bestMove();

// Main function
int main() {
    initializeBoard();
    while (true) {
        printBoard();
        if (checkWin(player)) {
            printf("Player X wins!\n");
            break;
        }
        if (isBoardFull()) {
            printf("It's a tie!\n");
            break;
        }
        playerMove();
        if (checkWin(player)) {
            printBoard();
            printf("Player X wins!\n");
            break;
        }
        if (isBoardFull()) {
            printBoard();
            printf("It's a tie!\n");
            break;
        }
        aiMove();
    }
    printBoard();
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
            if (board[i][j] == ' ') {
                return false;
            }
        }
    }
    return true;
}

bool checkWin(char mark) {
    // Check rows, columns, and diagonals
    for (int i = 0; i < SIZE; i++) {
        if ((board[i][0] == mark && board[i][1] == mark && board[i][2] == mark) ||
            (board[0][i] == mark && board[1][i] == mark && board[2][i] == mark)) {
            return true;
        }
    }
    if ((board[0][0] == mark && board[1][1] == mark && board[2][2] == mark) ||
        (board[0][2] == mark && board[1][1] == mark && board[2][0] == mark)) {
        return true;
    }
    return false;
}

void playerMove() {
    int row, col;
    printf("Player X, enter your move (row and column): ");
    scanf("%d %d", &row, &col);
    while (row < 0 || row >= SIZE || col < 0 || col >= SIZE || board[row][col] != ' ') {
        printf("Invalid move. Try again: ");
        scanf("%d %d", &row, &col);
    }
    board[row][col] = player;
}

void aiMove() {
    int move = bestMove();
    if (move != -1) {
        board[move / SIZE][move % SIZE] = ai;
        printf("AI O makes a move at: %d %d\n", move / SIZE, move % SIZE);
    }
}

int bestMove() {
    int bestValue = -1000;
    int move = -1;
    
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == ' ') {
                board[i][j] = ai;
                int moveValue = minimax(0, false);
                board[i][j] = ' ';
                
                if (moveValue > bestValue) {
                    move = i * SIZE + j;
                    bestValue = moveValue;
                }
            }
        }
    }
    return move;
}

int minimax(int depth, bool isMaximizing) {
    if (checkWin(ai)) return 10 - depth;
    if (checkWin(player)) return depth - 10;
    if (isBoardFull()) return 0;

    if (isMaximizing) {
        int bestValue = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == ' ') {
                    board[i][j] = ai;
                    bestValue = fmax(bestValue, minimax(depth + 1, false));
                    board[i][j] = ' ';
                }
            }
        }
        return bestValue;
    } else {
        int bestValue = 1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == ' ') {
                    board[i][j] = player;
                    bestValue = fmin(bestValue, minimax(depth + 1, true));
                    board[i][j] = ' ';
                }
            }
        }
        return bestValue;
    }
}