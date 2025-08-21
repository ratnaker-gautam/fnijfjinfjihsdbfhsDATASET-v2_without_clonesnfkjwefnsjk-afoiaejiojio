//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 3

char board[SIZE][SIZE];
char player = 'X', ai = 'O';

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
    while (true) {
        printf("Enter your move (row and column): ");
        scanf("%d %d", &row, &col);
        if (row < 0 || row >= SIZE || col < 0 || col >= SIZE || board[row][col] != ' ') {
            printf("Invalid move! Try again.\n");
        } else {
            board[row][col] = player;
            break;
        }
    }
}

int minimax(char tempBoard[SIZE][SIZE], bool isMaximizing) {
    if (checkWin(ai)) return 1;
    if (checkWin(player)) return -1;
    if (isBoardFull()) return 0;

    if (isMaximizing) {
        int bestScore = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (tempBoard[i][j] == ' ') {
                    tempBoard[i][j] = ai;
                    int score = minimax(tempBoard, false);
                    tempBoard[i][j] = ' ';
                    if (score > bestScore) {
                        bestScore = score;
                    }
                }
            }
        }
        return bestScore;
    } else {
        int bestScore = 1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (tempBoard[i][j] == ' ') {
                    tempBoard[i][j] = player;
                    int score = minimax(tempBoard, true);
                    tempBoard[i][j] = ' ';
                    if (score < bestScore) {
                        bestScore = score;
                    }
                }
            }
        }
        return bestScore;
    }
}

void aiMove() {
    int bestScore = -1000;
    int move[2] = {-1, -1}; // row, col

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == ' ') {
                board[i][j] = ai;
                int score = minimax(board, false);
                board[i][j] = ' ';
                if (score > bestScore) {
                    bestScore = score;
                    move[0] = i;
                    move[1] = j;
                }
            }
        }
    }
    if (move[0] != -1) {
        board[move[0]][move[1]] = ai;
    }
}

int main() {
    initializeBoard();
    printBoard();

    while (true) {
        playerMove();
        printBoard();
        if (checkWin(player)) {
            printf("You win!\n");
            break;
        }
        if (isBoardFull()) {
            printf("It's a tie!\n");
            break;
        }

        aiMove();
        printBoard();
        if (checkWin(ai)) {
            printf("AI wins!\n");
            break;
        }
        if (isBoardFull()) {
            printf("It's a tie!\n");
            break;
        }
    }

    return 0;
}