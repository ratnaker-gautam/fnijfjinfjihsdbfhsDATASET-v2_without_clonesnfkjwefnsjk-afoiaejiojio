//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 3

char board[SIZE][SIZE];
char player = 'X';
char ai = 'O';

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
            if (j < SIZE - 1)
                printf("|");
        }
        printf("\n");
        if (i < SIZE - 1)
            printf("---|---|---\n");
    }
    printf("\n");
}

bool isWinning(char symbol) {
    for (int i = 0; i < SIZE; i++) {
        if ((board[i][0] == symbol && board[i][1] == symbol && board[i][2] == symbol) ||
            (board[0][i] == symbol && board[1][i] == symbol && board[2][i] == symbol))
            return true;
    }
    if ((board[0][0] == symbol && board[1][1] == symbol && board[2][2] == symbol) ||
        (board[0][2] == symbol && board[1][1] == symbol && board[2][0] == symbol))
        return true;
      
    return false;
}

bool isDraw() {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (board[i][j] == ' ')
                return false;
    return true;
}

void playerMove() {
    int row, col;
    printf("Beloved, please choose your position (row and column): ");
    scanf("%d %d", &row, &col);
    while (row < 0 || row >= SIZE || col < 0 || col >= SIZE || board[row][col] != ' ') {
        printf("Ah, a place taken! Please choose again: ");
        scanf("%d %d", &row, &col);
    }
    board[row][col] = player;
}

int minimax(bool isMaximizing) {
    if (isWinning(ai)) return 10;
    if (isWinning(player)) return -10;
    if (isDraw()) return 0;
    
    if (isMaximizing) {
        int bestScore = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == ' ') {
                    board[i][j] = ai;
                    int score = minimax(false);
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
                    int score = minimax(true);
                    board[i][j] = ' ';
                    bestScore = (score < bestScore) ? score : bestScore;
                }
            }
        }
        return bestScore;
    }
}

void aiMove() {
    int bestScore = -1000;
    int moveRow = -1, moveCol = -1;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == ' ') {
                board[i][j] = ai;
                int score = minimax(false);
                board[i][j] = ' ';
                if (score > bestScore) {
                    bestScore = score;
                    moveRow = i;
                    moveCol = j;
                }
            }
        }
    }
    board[moveRow][moveCol] = ai;
    printf("Ah, my wise move speaks of affection! I place my O at (%d, %d)\n", moveRow, moveCol);
}

void playGame() {
    while (true) {
        printBoard();
        playerMove();
        if (isWinning(player)) {
            printBoard();
            printf("Oh dear! You have won my heart! Your victory is sweet!\n");
            break;
        }
        if (isDraw()) {
            printBoard();
            printf("In love's dance, we have drawn! What a beautiful tie!\n");
            break;
        }
        aiMove();
        if (isWinning(ai)) {
            printBoard();
            printf("Alas! I have succumbed to your charm! I win this round!\n");
            break;
        }
        if (isDraw()) {
            printBoard();
            printf("In love's playful game, we have reached an impasse!\n");
            break;
        }
    }
}

int main() {
    printf("Ah, my dear! Welcome to our Tic Tac Toe game of love!\n");
    initializeBoard();
    playGame();
    printf("Thank you for this delightful match! Until we meet again...\n");
    return 0;
}