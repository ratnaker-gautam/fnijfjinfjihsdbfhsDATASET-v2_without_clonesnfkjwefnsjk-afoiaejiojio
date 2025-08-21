//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: introspective
#include <stdio.h>
#include <stdlib.h>

#define PLAYER 'X'
#define AI 'O'
#define EMPTY ' '
#define SIZE 3

// Function prototypes
void printBoard(char board[SIZE][SIZE]);
void initializeBoard(char board[SIZE][SIZE]);
int isWin(char board[SIZE][SIZE], char player);
int isBoardFull(char board[SIZE][SIZE]);
void playerMove(char board[SIZE][SIZE]);
void aiMove(char board[SIZE][SIZE]);
int minimax(char board[SIZE][SIZE], int depth, int isMaximizing);
int findBestMove(char board[SIZE][SIZE]);
int evaluateBoard(char board[SIZE][SIZE]);

int main() {
    char board[SIZE][SIZE];
    initializeBoard(board);

    printf("Welcome to Tic Tac Toe!\n");
    
    while (1) {
        printBoard(board);
        
        // Player's turn
        playerMove(board);
        if (isWin(board, PLAYER)) {
            printBoard(board);
            printf("You win!\n");
            break;
        }
        if (isBoardFull(board)) {
            printBoard(board);
            printf("It's a draw!\n");
            break;
        }
        
        // AI's turn
        aiMove(board);
        if (isWin(board, AI)) {
            printBoard(board);
            printf("AI wins!\n");
            break;
        }
        if (isBoardFull(board)) {
            printBoard(board);
            printf("It's a draw!\n");
            break;
        }
    }

    return 0;
}

void printBoard(char board[SIZE][SIZE]) {
    printf("\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf(" %c ", board[i][j]);
            if (j < SIZE - 1) {
                printf("|");
            }
        }
        printf("\n");
        if (i < SIZE - 1) {
            printf("---|---|---\n");
        }
    }
    printf("\n");
}

void initializeBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = EMPTY;
        }
    }
}

int isWin(char board[SIZE][SIZE], char player) {
    // Check rows, columns, and diagonals
    for (int i = 0; i < SIZE; i++) {
        if ((board[i][0] == player && board[i][1] == player && board[i][2] == player) ||
            (board[0][i] == player && board[1][i] == player && board[2][i] == player)) {
            return 1;
        }
    }
    if ((board[0][0] == player && board[1][1] == player && board[2][2] == player) ||
        (board[0][2] == player && board[1][1] == player && board[2][0] == player)) {
        return 1;
    }
    return 0;
}

int isBoardFull(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) {
                return 0; // Found an empty space
            }
        }
    }
    return 1; // No empty spaces left
}

void playerMove(char board[SIZE][SIZE]) {
    int row, col;
    while (1) {
        printf("Enter your move (row and column: 0, 1, or 2): ");
        scanf("%d %d", &row, &col);
        if (row >= 0 && row < SIZE && col >= 0 && col < SIZE && board[row][col] == EMPTY) {
            board[row][col] = PLAYER;
            break;
        } else {
            printf("Invalid move, try again.\n");
        }
    }
}

void aiMove(char board[SIZE][SIZE]) {
    int bestMove = findBestMove(board);
    board[bestMove / SIZE][bestMove % SIZE] = AI;
}

int findBestMove(char board[SIZE][SIZE]) {
    int bestValue = -1000;
    int bestMove = -1;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = AI;
                int moveValue = minimax(board, 0, 0);
                board[i][j] = EMPTY;
                if (moveValue > bestValue) {
                    bestMove = i * SIZE + j;
                    bestValue = moveValue;
                }
            }
        }
    }
    return bestMove;
}

int minimax(char board[SIZE][SIZE], int depth, int isMaximizing) {
    if (isWin(board, AI)) return 10 - depth; // AI wins
    if (isWin(board, PLAYER)) return depth - 10; // Player wins
    if (isBoardFull(board)) return 0; // Draw

    if (isMaximizing) {
        int bestValue = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = AI;
                    bestValue = bestValue > minimax(board, depth + 1, 0) ? bestValue : minimax(board, depth + 1, 0);
                    board[i][j] = EMPTY;
                }
            }
        }
        return bestValue;
    } else {
        int bestValue = 1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = PLAYER;
                    bestValue = bestValue < minimax(board, depth + 1, 1) ? bestValue : minimax(board, depth + 1, 1);
                    board[i][j] = EMPTY;
                }
            }
        }
        return bestValue;
    }
}

int evaluateBoard(char board[SIZE][SIZE]) {
    if (isWin(board, AI)) return 10;
    if (isWin(board, PLAYER)) return -10;
    return 0;
}