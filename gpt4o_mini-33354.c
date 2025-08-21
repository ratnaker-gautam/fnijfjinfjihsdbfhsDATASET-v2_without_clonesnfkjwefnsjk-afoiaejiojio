//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define PLAYER 'X'
#define AI 'O'
#define EMPTY ' '

void printBoard(char board[3][3]);
bool checkWin(char board[3][3], char player);
bool isBoardFull(char board[3][3]);
void playerMove(char board[3][3]);
void aiMove(char board[3][3]);
int minimax(char board[3][3], int depth, bool isMaximizing);
int score(char board[3][3]);
bool isValidMove(char board[3][3], int row, int col);
void clearScreen();

int main() {
    char board[3][3] = {
        {EMPTY, EMPTY, EMPTY},
        {EMPTY, EMPTY, EMPTY},
        {EMPTY, EMPTY, EMPTY}
    };

    printf("Welcome to Tic Tac Toe!\n");
    printBoard(board);

    while (true) {
        playerMove(board);
        clearScreen();
        printBoard(board);
        if (checkWin(board, PLAYER)) {
            printf("You Win!\n");
            break;
        }
        if (isBoardFull(board)) {
            printf("It's a Draw!\n");
            break;
        }
        
        aiMove(board);
        clearScreen();
        printBoard(board);
        if (checkWin(board, AI)) {
            printf("AI Wins!\n");
            break;
        }
        if (isBoardFull(board)) {
            printf("It's a Draw!\n");
            break;
        }
    }

    return 0;
}

void printBoard(char board[3][3]) {
    printf("Current Board:\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf(" %c ", board[i][j]);
            if (j < 2) printf("|");
        }
        printf("\n");
        if (i < 2) printf("---|---|---\n");
    }
}

bool checkWin(char board[3][3], char player) {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player) return true;
        if (board[0][i] == player && board[1][i] == player && board[2][i] == player) return true;
    }
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player) return true;
    if (board[0][2] == player && board[1][1] == player && board[2][0] == player) return true;
    return false;
}

bool isBoardFull(char board[3][3]) {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] == EMPTY) return false;
    return true;
}

void playerMove(char board[3][3]) {
    int row, col;
    while (true) {
        printf("Enter your move (row and column: 0-2): ");
        scanf("%d %d", &row, &col);
        if (isValidMove(board, row, col)) {
            board[row][col] = PLAYER;
            break;
        } else {
            printf("Invalid move. Try again.\n");
        }
    }
}

void aiMove(char board[3][3]) {
    int bestScore = -1000;
    int bestMove[2] = {-1, -1};

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = AI;
                int scoreValue = minimax(board, 0, false);
                board[i][j] = EMPTY; // Undo move
                if (scoreValue > bestScore) {
                    bestScore = scoreValue;
                    bestMove[0] = i;
                    bestMove[1] = j;
                }
            }
        }
    }
    if (bestMove[0] != -1) {
        board[bestMove[0]][bestMove[1]] = AI;
    }
}

int minimax(char board[3][3], int depth, bool isMaximizing) {
    if (checkWin(board, AI)) return 1;
    if (checkWin(board, PLAYER)) return -1;
    if (isBoardFull(board)) return 0;

    if (isMaximizing) {
        int bestScore = -1000;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = AI;
                    int scoreValue = minimax(board, depth + 1, false);
                    board[i][j] = EMPTY; // Undo move
                    bestScore = (scoreValue > bestScore) ? scoreValue : bestScore;
                }
            }
        }
        return bestScore;
    } else {
        int bestScore = 1000;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = PLAYER;
                    int scoreValue = minimax(board, depth + 1, true);
                    board[i][j] = EMPTY; // Undo move
                    bestScore = (scoreValue < bestScore) ? scoreValue : bestScore;
                }
            }
        }
        return bestScore;
    }
}

bool isValidMove(char board[3][3], int row, int col) {
    return (row >= 0 && row < 3 && col >= 0 && col < 3 && board[row][col] == EMPTY);
}

void clearScreen() {
    printf("\033[H\033[J"); // ANSI escape code to clear the screen
}