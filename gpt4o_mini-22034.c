//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 3
#define PLAYER_X 'X'
#define PLAYER_O 'O'
#define EMPTY ' '

char board[SIZE][SIZE];

// Function prototypes
void initializeBoard();
void printBoard();
bool isBoardFull();
bool checkWin(char player);
void playerMove(char player);
void aiMove(char player);
int evaluateBoard();
int minimax(int depth, bool isMaximizing);
void playGame();

int main() {
    playGame();
    return 0;
}

// Function to initialize the game board
void initializeBoard() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = EMPTY;
        }
    }
}

// Function to print the game board
void printBoard() {
    printf("Current Board:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

// Function to check if the board is full
bool isBoardFull() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) {
                return false;
            }
        }
    }
    return true;
}

// Function to check if a player has won
bool checkWin(char player) {
    // Check rows and columns
    for (int i = 0; i < SIZE; i++) {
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

// Function for player's move
void playerMove(char player) {
    int row, col;
    while (true) {
        printf("Player (%c), enter your move (row and column): ", player);
        scanf("%d %d", &row, &col);
        if (row >= 0 && row < SIZE && col >= 0 && col < SIZE && board[row][col] == EMPTY) {
            board[row][col] = player;
            break;
        } else {
            printf("Invalid move. Try again.\n");
        }
    }
}

// Function for AI's move
void aiMove(char player) {
    int bestValue = -1000;
    int bestRow = -1, bestCol = -1;
    
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = player;
                int moveValue = minimax(0, false);
                board[i][j] = EMPTY;
                if (moveValue > bestValue) {
                    bestRow = i;
                    bestCol = j;
                    bestValue = moveValue;
                }
            }
        }
    }
    
    board[bestRow][bestCol] = player;
    printf("AI (%c) played at (%d, %d)\n", player, bestRow, bestCol);
}

// Minimax algorithm
int minimax(int depth, bool isMaximizing) {
    if (checkWin(PLAYER_O)) return 10 - depth; // AI wins
    if (checkWin(PLAYER_X)) return depth - 10; // Player wins
    if (isBoardFull()) return 0; // Draw
    
    if (isMaximizing) {
        int bestValue = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = PLAYER_O;
                    bestValue = (bestValue > minimax(depth + 1, false)) ? bestValue : minimax(depth + 1, false);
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
                    board[i][j] = PLAYER_X;
                    bestValue = (bestValue < minimax(depth + 1, true)) ? bestValue : minimax(depth + 1, true);
                    board[i][j] = EMPTY;
                }
            }
        }
        return bestValue;
    }
}

// Main game loop
void playGame() {
    char currentPlayer = PLAYER_X;
    initializeBoard();
    while (true) {
        printBoard();
        if (currentPlayer == PLAYER_X) {
            playerMove(currentPlayer);
        } else {
            aiMove(currentPlayer);
        }
        
        if (checkWin(currentPlayer)) {
            printBoard();
            printf("Player %c wins!\n", currentPlayer);
            break;
        }

        if (isBoardFull()) {
            printBoard();
            printf("It's a draw!\n");
            break;
        }
        
        currentPlayer = (currentPlayer == PLAYER_X) ? PLAYER_O : PLAYER_X;
    }
}