//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: detailed
#include <stdio.h>
#include <stdlib.h>

#define PLAYER 'X'
#define AI 'O'
#define EMPTY ' '
#define SIZE 3

char board[SIZE][SIZE];

// Function to initialize the game board
void initBoard() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = EMPTY;
        }
    }
}

// Function to display the board
void displayBoard() {
    printf("\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf(" %c ", board[i][j]);
            if (j < SIZE - 1) printf("|");
        }
        printf("\n");
        if (i < SIZE - 1) {
            printf("-----------\n");
        }
    }
    printf("\n");
}

// Function to check the winning condition
char checkWinner() {
    // Check rows and columns
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != EMPTY) 
            return board[i][0];
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[0][i] != EMPTY) 
            return board[0][i];
    }

    // Check diagonals
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != EMPTY)
        return board[0][0];
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != EMPTY)
        return board[0][2];

    return EMPTY; // No winner yet
}

// Function to check if the board is full
int isBoardFull() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) return 0;
        }
    }
    return 1; // Board is full
}

// Minimax algorithm to determine the best move for AI
int minimax(int depth, int isMaximizing) {
    char winner = checkWinner();
    if (winner == AI) return 10 - depth;
    if (winner == PLAYER) return depth - 10;
    if (isBoardFull()) return 0;

    if (isMaximizing) {
        int bestScore = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = AI;
                    int score = minimax(depth + 1, 0);
                    board[i][j] = EMPTY;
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
                    int score = minimax(depth + 1, 1);
                    board[i][j] = EMPTY;
                    bestScore = score < bestScore ? score : bestScore;
                }
            }
        }
        return bestScore;
    }
}

// Function for AI to make a move
void aiMove() {
    int bestValue = -1000;
    int moveRow = -1, moveCol = -1;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = AI;
                int moveValue = minimax(0, 0);
                board[i][j] = EMPTY;
                if (moveValue > bestValue) {
                    moveRow = i;
                    moveCol = j;
                    bestValue = moveValue;
                }
            }
        }
    }

    board[moveRow][moveCol] = AI;
}

// Main game loop
int main() {
    int row, col;
    char winner;

    initBoard();
    printf("Welcome to Tic Tac Toe! You are 'X'.\n");

    while (1) {
        displayBoard();
        printf("Enter your move (row and column): ");
        scanf("%d %d", &row, &col);
        row--; col--; // Adjust for 0-indexing

        if (row < 0 || row >= SIZE || col < 0 || col >= SIZE || board[row][col] != EMPTY) {
            printf("Invalid move, try again.\n");
            continue;
        }

        board[row][col] = PLAYER;

        winner = checkWinner();
        if (winner == PLAYER) {
            displayBoard();
            printf("You win!\n");
            break;
        }

        if (isBoardFull()) {
            displayBoard();
            printf("It's a tie!\n");
            break;
        }

        aiMove();
        winner = checkWinner();
        if (winner == AI) {
            displayBoard();
            printf("AI wins!\n");
            break;
        }

        if (isBoardFull()) {
            displayBoard();
            printf("It's a tie!\n");
            break;
        }
    }

    return 0;
}