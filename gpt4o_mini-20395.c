//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 3
#define PLAYER 'X'
#define AI 'O'
#define EMPTY ' '

void displayBoard(char board[SIZE][SIZE]);
bool checkWin(char board[SIZE][SIZE], char player);
bool isBoardFull(char board[SIZE][SIZE]);
void playerMove(char board[SIZE][SIZE]);
void aiMove(char board[SIZE][SIZE]);
int minimax(char board[SIZE][SIZE], int depth, bool isMaximizing);
int evaluate(char board[SIZE][SIZE]);

int main() {
    char board[SIZE][SIZE] = {{EMPTY, EMPTY, EMPTY}, 
                               {EMPTY, EMPTY, EMPTY}, 
                               {EMPTY, EMPTY, EMPTY}};
    
    printf("Welcome to Tic Tac Toe!\n");
    displayBoard(board);
    
    while (true) {
        playerMove(board);
        displayBoard(board);
        if (checkWin(board, PLAYER)) {
            printf("Congratulations! You win!\n");
            break;
        }
        if (isBoardFull(board)) {
            printf("It's a draw!\n");
            break;
        }
        
        aiMove(board);
        displayBoard(board);
        if (checkWin(board, AI)) {
            printf("AI wins! Better luck next time.\n");
            break;
        }
        if (isBoardFull(board)) {
            printf("It's a draw!\n");
            break;
        }
    }
    
    return 0;
}

void displayBoard(char board[SIZE][SIZE]) {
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

bool checkWin(char board[SIZE][SIZE], char player) {
    for (int i = 0; i < SIZE; i++) {
        // Check rows and columns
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
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) return false;
        }
    }
    return true;
}

void playerMove(char board[SIZE][SIZE]) {
    int row, col;
    while (true) {
        printf("Enter your move (row and column) (0-2): ");
        scanf("%d %d", &row, &col);
        if (row >= 0 && row < SIZE && col >= 0 && col < SIZE && board[row][col] == EMPTY) {
            board[row][col] = PLAYER;
            break;
        } else {
            printf("Invalid move. Try again.\n");
        }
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
                int score = minimax(board, 0, false);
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

int minimax(char board[SIZE][SIZE], int depth, bool isMaximizing) {
    int score = evaluate(board);

    if (score == 10) return score - depth; // AI win
    if (score == -10) return score + depth; // Player win
    if (isBoardFull(board)) return 0; // Draw

    if (isMaximizing) {
        int best = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = AI;
                    best = (best > minimax(board, depth + 1, false)) ? best : minimax(board, depth + 1, false);
                    board[i][j] = EMPTY;
                }
            }
        }
        return best;
    } else {
        int best = 1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = PLAYER;
                    best = (best < minimax(board, depth + 1, true)) ? best : minimax(board, depth + 1, true);
                    board[i][j] = EMPTY;
                }
            }
        }
        return best;
    }
}

int evaluate(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == AI && board[i][1] == AI && board[i][2] == AI) return 10;
        if (board[0][i] == AI && board[1][i] == AI && board[2][i] == AI) return 10;
        if (board[i][0] == PLAYER && board[i][1] == PLAYER && board[i][2] == PLAYER) return -10;
        if (board[0][i] == PLAYER && board[1][i] == PLAYER && board[2][i] == PLAYER) return -10;
    }
    if (board[0][0] == AI && board[1][1] == AI && board[2][2] == AI) return 10;
    if (board[0][2] == AI && board[1][1] == AI && board[2][0] == AI) return 10;
    if (board[0][0] == PLAYER && board[1][1] == PLAYER && board[2][2] == PLAYER) return -10;
    if (board[0][2] == PLAYER && board[1][1] == PLAYER && board[2][0] == PLAYER) return -10;
    return 0;
}