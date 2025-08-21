//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 3

void initializeBoard(char board[SIZE][SIZE]);
void printBoard(char board[SIZE][SIZE]);
bool isWinner(char board[SIZE][SIZE], char player);
bool isBoardFull(char board[SIZE][SIZE]);
void playerMove(char board[SIZE][SIZE]);
void aiMove(char board[SIZE][SIZE]);
int minimax(char board[SIZE][SIZE], bool isMaximizing);
int findBestMove(char board[SIZE][SIZE]);

int main() {
    char board[SIZE][SIZE];
    initializeBoard(board);
    
    char currentPlayer = 'X'; // 'X' is player, 'O' is AI
    while (true) {
        printBoard(board);
        
        if (currentPlayer == 'X') {
            playerMove(board);
            if (isWinner(board, 'X')) {
                printBoard(board);
                printf("Player X wins!\n");
                break;
            }
            currentPlayer = 'O';
        } else {
            aiMove(board);
            if (isWinner(board, 'O')) {
                printBoard(board);
                printf("Player O wins!\n");
                break;
            }
            currentPlayer = 'X';
        }
        
        if (isBoardFull(board)) {
            printBoard(board);
            printf("It's a draw!\n");
            break;
        }
    }
    
    return 0;
}

void initializeBoard(char board[SIZE][SIZE]) {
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
        if (i < SIZE - 1) printf("---|---|---\n");
    }
    printf("\n");
}

bool isWinner(char board[SIZE][SIZE], char player) {
    // Check rows, columns, and diagonals for a winner.
    for (int i = 0; i < SIZE; i++) {
        if ((board[i][0] == player && board[i][1] == player && board[i][2] == player) ||
            (board[0][i] == player && board[1][i] == player && board[2][i] == player)) {
            return true;
        }
    }
    return (board[0][0] == player && board[1][1] == player && board[2][2] == player) ||
           (board[0][2] == player && board[1][1] == player && board[2][0] == player);
}

bool isBoardFull(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == ' ') {
                return false;
            }
        }
    }
    return true;
}

void playerMove(char board[SIZE][SIZE]) {
    int row, col;
    while (true) {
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
    int bestMove = findBestMove(board);
    board[bestMove / SIZE][bestMove % SIZE] = 'O';
}

int minimax(char board[SIZE][SIZE], bool isMaximizing) {
    if (isWinner(board, 'O')) return 1;
    if (isWinner(board, 'X')) return -1;
    if (isBoardFull(board)) return 0;

    int bestScore = isMaximizing ? -1000 : 1000;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == ' ') {
                board[i][j] = isMaximizing ? 'O' : 'X';
                int score = minimax(board, !isMaximizing);
                board[i][j] = ' ';
                bestScore = isMaximizing ? (score > bestScore ? score : bestScore) : (score < bestScore ? score : bestScore);
            }
        }
    }
    return bestScore;
}

int findBestMove(char board[SIZE][SIZE]) {
    int bestValue = -1000;
    int bestMove = -1;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == ' ') {
                board[i][j] = 'O'; // AI's move
                int moveValue = minimax(board, false);
                board[i][j] = ' '; // Undo move
                if (moveValue > bestValue) {
                    bestMove = i * SIZE + j;
                    bestValue = moveValue;
                }
            }
        }
    }
    return bestMove;
}