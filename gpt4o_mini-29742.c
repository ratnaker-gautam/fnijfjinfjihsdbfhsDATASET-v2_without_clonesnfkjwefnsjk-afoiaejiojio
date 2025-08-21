//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 3
#define EMPTY ' '
#define PLAYER 'X'
#define AI 'O'

// Function to initialize the game board
void initBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = EMPTY;
        }
    }
}

// Function to display the current board
void displayBoard(char board[SIZE][SIZE]) {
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

// Function to check for a win
int checkWin(char board[SIZE][SIZE], char player) {
    for (int i = 0; i < SIZE; i++) {
        if ((board[i][0] == player && board[i][1] == player && board[i][2] == player) || // rows
            (board[0][i] == player && board[1][i] == player && board[2][i] == player)) { // columns
            return 1;
        }
    }
    // Check diagonals
    if ((board[0][0] == player && board[1][1] == player && board[2][2] == player) ||
        (board[0][2] == player && board[1][1] == player && board[2][0] == player)) {
        return 1;
    }
    return 0;
}

// Function to check if the board is full
int isFull(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) {
                return 0;
            }
        }
    }
    return 1;
}

// Function for the AI to make a move
void aiMove(char board[SIZE][SIZE]) {
    int bestScore = -1000;
    int moveRow = -1;
    int moveCol = -1;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = AI;
                int score = -miniMax(board, 0);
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
    printf("AI places an '%c' at [%d][%d].\n", AI, moveRow, moveCol);
}

// Minimax algorithm to determine the best move
int miniMax(char board[SIZE][SIZE], int depth) {
    if (checkWin(board, AI)) return 10 - depth;
    if (checkWin(board, PLAYER)) return depth - 10;
    if (isFull(board)) return 0;

    int bestScore = (depth % 2 == 0) ? -1000 : 1000;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = (depth % 2 == 0) ? AI : PLAYER;
                int score = miniMax(board, depth + 1);
                board[i][j] = EMPTY;

                if (depth % 2 == 0) {
                    bestScore = (score > bestScore) ? score : bestScore;
                } else {
                    bestScore = (score < bestScore) ? score : bestScore;
                }
            }
        }
    }
    return bestScore;
}

// Function to play the game
void playGame() {
    char board[SIZE][SIZE];
    initBoard(board);
    int turn = 1;

    while (1) {
        displayBoard(board);
        if (turn % 2 != 0) { // Player's turn
            int row, col;
            printf("Your turn, enter row and column (0-2) separated by space: ");
            scanf("%d %d", &row, &col);
            if (board[row][col] == EMPTY) {
                board[row][col] = PLAYER;
                printf("You placed an 'X'!\n");
            } else {
                printf("That spot is taken, try again!\n");
                continue;
            }
        } else { // AI's turn
            aiMove(board);
        }

        if (checkWin(board, PLAYER)) {
            displayBoard(board);
            printf("Congratulations! You win!\n");
            break;
        } else if (checkWin(board, AI)) {
            displayBoard(board);
            printf("The AI wins! Better luck next time!\n");
            break;
        } else if (isFull(board)) {
            displayBoard(board);
            printf("It's a tie! Nicely played!\n");
            break;
        }
        turn++;
    }
}

int main() {
    printf("Welcome to Tic Tac Toe! Let the games begin!\n");
    playGame();
    return 0;
}