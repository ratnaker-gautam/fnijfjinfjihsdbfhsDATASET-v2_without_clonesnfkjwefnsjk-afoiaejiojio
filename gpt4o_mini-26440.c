//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 3

// Function to print the Tic Tac Toe board
void printBoard(char board[SIZE][SIZE]) {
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

// Function to check if the game has been won
bool checkWin(char board[SIZE][SIZE], char player) {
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

// Function to check if the board is full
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

// Minimax algorithm to determine the best move for AI
int minimax(char board[SIZE][SIZE], int depth, bool isMaximizing) {
    char player = isMaximizing ? 'O' : 'X';
    char opponent = isMaximizing ? 'X' : 'O';

    if (checkWin(board, opponent)) return -10 + depth;
    if (checkWin(board, player)) return 10 - depth;
    if (isBoardFull(board)) return 0;

    if (isMaximizing) {
        int bestScore = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == ' ') {
                    board[i][j] = player;
                    int score = minimax(board, depth + 1, false);
                    board[i][j] = ' ';
                    bestScore = score > bestScore ? score : bestScore;
                }
            }
        }
        return bestScore;
    } else {
        int bestScore = 1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == ' ') {
                    board[i][j] = opponent;
                    int score = minimax(board, depth + 1, true);
                    board[i][j] = ' ';
                    bestScore = score < bestScore ? score : bestScore;
                }
            }
        }
        return bestScore;
    }
}

// Function for the AI to choose a move
void aiMove(char board[SIZE][SIZE]) {
    int bestValue = -1000;
    int bestMoveRow = -1, bestMoveCol = -1;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == ' ') {
                board[i][j] = 'O'; // AI player
                int moveValue = minimax(board, 0, false);
                board[i][j] = ' ';

                if (moveValue > bestValue) {
                    bestValue = moveValue;
                    bestMoveRow = i;
                    bestMoveCol = j;
                }
            }
        }
    }

    if (bestMoveRow != -1 && bestMoveCol != -1) {
        board[bestMoveRow][bestMoveCol] = 'O';
    }
}

int main() {
    char board[SIZE][SIZE] = {
        {' ', ' ', ' '},
        {' ', ' ', ' '},
        {' ', ' ', ' '}
    };
    
    printf("Welcome to Tic Tac Toe!\n");
    printBoard(board);

    while (true) {
        int playerRow, playerCol;
        printf("Enter your move (row and column): ");
        scanf("%d %d", &playerRow, &playerCol);

        if (playerRow < 0 || playerRow >= SIZE || playerCol < 0 || playerCol >= SIZE || board[playerRow][playerCol] != ' ') {
            printf("Invalid move. Try again.\n");
            continue;
        }

        board[playerRow][playerCol] = 'X'; // Player move
        printBoard(board);

        if (checkWin(board, 'X')) {
            printf("Congratulations! You win!\n");
            break;
        }

        if (isBoardFull(board)) {
            printf("It's a tie!\n");
            break;
        }

        aiMove(board);
        printBoard(board);

        if (checkWin(board, 'O')) {
            printf("AI wins! Better luck next time.\n");
            break;
        }

        if (isBoardFull(board)) {
            printf("It's a tie!\n");
            break;
        }
    }

    return 0;
}