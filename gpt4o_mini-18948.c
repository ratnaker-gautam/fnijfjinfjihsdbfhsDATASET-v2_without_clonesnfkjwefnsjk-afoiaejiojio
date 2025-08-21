//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define EMPTY ' '
#define PLAYER 'X'
#define COMPUTER 'O'

void initializeBoard(char board[3][3]);
void printBoard(char board[3][3]);
bool checkWin(char board[3][3], char player);
bool checkFull(char board[3][3]);
void playerMove(char board[3][3]);
void computerMove(char board[3][3]);
int minimax(char board[3][3], int depth, bool isMaximizing);
int findBestMove(char board[3][3]);
void playGame();

int main() {
    printf("Welcome to Tic Tac Toe!\n");
    playGame();
    return 0;
}

void playGame() {
    char board[3][3];
    initializeBoard(board);

    while (true) {
        printBoard(board);
        playerMove(board);
        if (checkWin(board, PLAYER)) {
            printBoard(board);
            printf("Congratulations! You win!\n");
            break;
        }
        if (checkFull(board)) {
            printBoard(board);
            printf("It's a tie!\n");
            break;
        }
        
        computerMove(board);
        if (checkWin(board, COMPUTER)) {
            printBoard(board);
            printf("Computer wins! Better luck next time!\n");
            break;
        }
        if (checkFull(board)) {
            printBoard(board);
            printf("It's a tie!\n");
            break;
        }
    }
}

void initializeBoard(char board[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = EMPTY;
        }
    }
}

void printBoard(char board[3][3]) {
    printf("\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf(" %c ", board[i][j]);
            if (j < 2) printf("|");
        }
        printf("\n");
        if (i < 2) printf("---|---|---\n");
    }
    printf("\n");
}

bool checkWin(char board[3][3], char player) {
    // Check rows, columns, and diagonals
    for (int i = 0; i < 3; i++) {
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

bool checkFull(char board[3][3]) {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] == EMPTY)
                return false;
    return true;
}

void playerMove(char board[3][3]) {
    int row, col;
    while (true) {
        printf("Enter your move (row and column): ");
        scanf("%d %d", &row, &col);
        if (row >= 0 && row < 3 && col >= 0 && col < 3 && board[row][col] == EMPTY) {
            board[row][col] = PLAYER;
            break;
        } else {
            printf("Invalid move! Try again.\n");
        }
    }
}

void computerMove(char board[3][3]) {
    int bestMove = findBestMove(board);
    board[bestMove / 3][bestMove % 3] = COMPUTER;
    printf("Computer placed an 'O' in position %d\n", bestMove);
}

int findBestMove(char board[3][3]) {
    int bestScore = -1000;
    int bestMove = -1;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = COMPUTER;  
                int score = minimax(board, 0, false);
                board[i][j] = EMPTY;  
    
                if (score > bestScore) {
                    bestScore = score;
                    bestMove = i * 3 + j;
                }
            }
        }
    }
    return bestMove;
}

int minimax(char board[3][3], int depth, bool isMaximizing) {
    if (checkWin(board, COMPUTER)) return 10 - depth;
    if (checkWin(board, PLAYER)) return depth - 10;
    if (checkFull(board)) return 0;

    if (isMaximizing) {
        int bestScore = -1000;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = COMPUTER;
                    int score = minimax(board, depth + 1, false);
                    board[i][j] = EMPTY;
                    bestScore = score > bestScore ? score : bestScore;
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
                    int score = minimax(board, depth + 1, true);
                    board[i][j] = EMPTY;
                    bestScore = score < bestScore ? score : bestScore;
                }
            }
        }
        return bestScore;
    }
}