//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 3 // Size of the Tic Tac Toe board
#define EMPTY ' ' // Indicates an empty cell
#define PLAYER 'X' // Player symbol
#define AI 'O' // AI symbol

char board[SIZE][SIZE]; // Game board
int moves; // Count of the number of moves made

// Function prototypes
void initializeBoard();
void printBoard();
bool isBoardFull();
bool checkWin(char player);
void playerMove();
void aiMove();
int minimax(int depth, bool isMaximizing);
int getBestMove();

int main() {
    initializeBoard();
    printf("Tic Tac Toe\n");
    printBoard();

    while (true) {
        playerMove();
        printBoard();
        if (checkWin(PLAYER)) {
            printf("Player wins!\n");
            break;
        }
        if (isBoardFull()) {
            printf("It's a draw!\n");
            break;
        }

        aiMove();
        printBoard();
        if (checkWin(AI)) {
            printf("AI wins!\n");
            break;
        }
        if (isBoardFull()) {
            printf("It's a draw!\n");
            break;
        }
    }

    return 0;
}

// Function to initialize the game board
void initializeBoard() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = EMPTY;
        }
    }
    moves = 0;
}

// Function to print the game board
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

// Function to check if the board is full
bool isBoardFull() {
    return moves == SIZE * SIZE;
}

// Function to check if a player has won
bool checkWin(char player) {
    for (int i = 0; i < SIZE; i++) {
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

// Function for the player's move
void playerMove() {
    int row, col;
    while (true) {
        printf("Enter your move (row and column): ");
        scanf("%d %d", &row, &col);
        if (row >= 0 && row < SIZE && col >= 0 && col < SIZE && board[row][col] == EMPTY) {
            board[row][col] = PLAYER;
            moves++;
            break;
        } else {
            printf("Invalid move. Try again.\n");
        }
    }
}

// Function for the AI's move
void aiMove() {
    printf("AI is making a move...\n");
    int bestMove = getBestMove();
    board[bestMove / SIZE][bestMove % SIZE] = AI;
    moves++;
}

// Minimax algorithm to determine the best move
int minimax(int depth, bool isMaximizing) {
    if (checkWin(AI)) return 10 - depth;
    if (checkWin(PLAYER)) return depth - 10;
    if (isBoardFull()) return 0;

    if (isMaximizing) {
        int bestScore = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = AI;
                    moves++;
                    int score = minimax(depth + 1, false);
                    board[i][j] = EMPTY;
                    moves--;
                    bestScore = score > bestScore ? score : bestScore;
                }
            }
        }
        return bestScore;
    } else {
        int bestScore = 1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = PLAYER;
                    moves++;
                    int score = minimax(depth + 1, true);
                    board[i][j] = EMPTY;
                    moves--;
                    bestScore = score < bestScore ? score : bestScore;
                }
            }
        }
        return bestScore;
    }
}

// Function to get the best move for the AI
int getBestMove() {
    int bestScore = -1000;
    int bestMove = -1;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = AI;
                moves++;
                int score = minimax(0, false);
                board[i][j] = EMPTY;
                moves--;
                if (score > bestScore) {
                    bestScore = score;
                    bestMove = i * SIZE + j;
                }
            }
        }
    }
    return bestMove;
}