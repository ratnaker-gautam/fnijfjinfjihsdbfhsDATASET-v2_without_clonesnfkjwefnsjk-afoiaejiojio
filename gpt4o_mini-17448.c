//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 8
#define MAX_DEPTH 3

char board[SIZE][SIZE];

void initializeBoard() {
    memset(board, '.', sizeof(board));
    // Setting up pieces for simplicity (only pawns and kings are represented)
    for (int i = 0; i < SIZE; i++) {
        board[1][i] = 'P'; // White Pawns
        board[6][i] = 'p'; // Black Pawns
    }
    board[0][4] = 'K'; // White King
    board[7][4] = 'k'; // Black King
}

void printBoard() {
    for (int i = SIZE - 1; i >= 0; i--) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int evaluateBoard() {
    int score = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == 'P') score += 1; // White pieces
            if (board[i][j] == 'p') score -= 1; // Black pieces
        }
    }
    return score;
}

int minimax(int depth, int isMaximizing) {
    if (depth == 0) {
        return evaluateBoard();
    }

    if (isMaximizing) {
        int bestVal = -1000;
        // Simulate possible white moves (pawns only)
        for (int i = 0; i < SIZE; i++) {
            if (board[1][i] == 'P') {
                if (board[2][i] == '.') {
                    board[1][i] = '.';
                    board[2][i] = 'P';
                    bestVal = (bestVal > minimax(depth - 1, 0)) ? bestVal : minimax(depth - 1, 0);
                    board[2][i] = '.';
                    board[1][i] = 'P';
                }
            }
        }
        return bestVal;
    } else {
        int bestVal = 1000;
        // Simulate possible black moves (pawns only)
        for (int i = 0; i < SIZE; i++) {
            if (board[6][i] == 'p') {
                if (board[5][i] == '.') {
                    board[6][i] = '.';
                    board[5][i] = 'p';
                    bestVal = (bestVal < minimax(depth - 1, 1)) ? bestVal : minimax(depth - 1, 1);
                    board[5][i] = '.';
                    board[6][i] = 'p';
                }
            }
        }
        return bestVal;
    }
}

void makeBestMove() {
    int bestVal = -1000;
    int bestMove = -1;

    for (int i = 0; i < SIZE; i++) {
        if (board[1][i] == 'P') {
            if (board[2][i] == '.') {
                board[1][i] = '.';
                board[2][i] = 'P';
                int moveVal = minimax(MAX_DEPTH - 1, 0);
                if (moveVal > bestVal) {
                    bestVal = moveVal;
                    bestMove = i;
                }
                board[2][i] = '.';
                board[1][i] = 'P';
            }
        }
    }

    if (bestMove != -1) {
        board[1][bestMove] = '.';
        board[2][bestMove] = 'P';
    }
}

int main() {
    initializeBoard();
    printf("Initial Board:\n");
    printBoard();

    for (int turn = 0; turn < 5; turn++) {
        makeBestMove();
        printf("\nBoard after White's move:\n");
        printBoard();
        // Add a simple random move for black just for demonstration
        int randomCol = rand() % SIZE;
        if (board[6][randomCol] == 'p') {
            board[6][randomCol] = '.';
            board[5][randomCol] = 'p';
        }
        printf("\nBoard after Black's move:\n");
        printBoard();
    }

    return 0;
}