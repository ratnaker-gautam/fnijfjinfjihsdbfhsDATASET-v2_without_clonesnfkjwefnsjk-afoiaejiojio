//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 3 // The size of the Tic Tac Toe board

char board[SIZE][SIZE];
char currentPlayer;
char aiPlayer;
char humanPlayer;

void initializeBoard() {
    for(int i = 0; i < SIZE; i++) {
        for(int j = 0; j < SIZE; j++) {
            board[i][j] = ' ';
        }
    }
}

void printBoard() {
    printf("\nCurrent Board:\n");
    for(int i = 0; i < SIZE; i++) {
        for(int j = 0; j < SIZE; j++) {
            printf("%c", board[i][j]);
            if (j < SIZE - 1) printf(" | ");
        }
        printf("\n");
        if (i < SIZE - 1) {
            printf("---------\n");
        }
    }
    printf("\n");
}

bool isBoardFull() {
    for(int i = 0; i < SIZE; i++) {
        for(int j = 0; j < SIZE; j++) {
            if(board[i][j] == ' ') return false;
        }
    }
    return true;
}

bool checkWin(char player) {
    for(int i = 0; i < SIZE; i++) {
        if ((board[i][0] == player && board[i][1] == player && board[i][2] == player) || 
            (board[0][i] == player && board[1][i] == player && board[2][i] == player)) {
            return true;
        }
    }
    if ((board[0][0] == player && board[1][1] == player && board[2][2] == player) ||
        (board[0][2] == player && board[1][1] == player && board[2][0] == player)) {
        return true;
    }
    return false;
}

void humanMove() {
    int row, col;
    while (true) {
        printf("Enter your move (row and column): ");
        scanf("%d %d", &row, &col);
        if (row >= 0 && row < SIZE && col >= 0 && col < SIZE && board[row][col] == ' ') {
            board[row][col] = humanPlayer;
            break;
        } else {
            printf("Invalid move. Try again.\n");
        }
    }
}

int minimax(bool isMaximizing) {
    if (checkWin(aiPlayer)) return 1; // AI wins
    if (checkWin(humanPlayer)) return -1; // Human wins
    if (isBoardFull()) return 0; // Draw

    if (isMaximizing) {
        int bestScore = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == ' ') {
                    board[i][j] = aiPlayer;
                    int score = minimax(false);
                    board[i][j] = ' ';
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
                if (board[i][j] == ' ') {
                    board[i][j] = humanPlayer;
                    int score = minimax(true);
                    board[i][j] = ' ';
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
    int moveRow = -1, moveCol = -1;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == ' ') {
                board[i][j] = aiPlayer;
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
    
    if (moveRow != -1 && moveCol != -1) {
        board[moveRow][moveCol] = aiPlayer;
    }
}

void playGame() {
    while (true) {
        printBoard();
        if (currentPlayer == humanPlayer) {
            humanMove();
            if (checkWin(humanPlayer)) {
                printBoard();
                printf("You win!\n");
                break;
            }
            currentPlayer = aiPlayer;
        } else {
            aiMove();
            if (checkWin(aiPlayer)) {
                printBoard();
                printf("AI wins!\n");
                break;
            }
            currentPlayer = humanPlayer;
        }
        if (isBoardFull()) {
            printBoard();
            printf("It's a draw!\n");
            break;
        }
    }
}

int main() {
    initializeBoard();
    humanPlayer = 'X';
    aiPlayer = 'O';
    currentPlayer = humanPlayer;
    
    printf("Welcome to Tic Tac Toe!\n");
    printf("You are '%c' and the AI is '%c'.\n", humanPlayer, aiPlayer);
    
    playGame();
    
    return 0;
}