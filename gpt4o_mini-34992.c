//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: modular
#include <stdio.h>

#define SIZE 3
#define EMPTY ' '
#define PLAYER 'X'
#define AI 'O'

// Function prototypes
void initializeBoard(char board[SIZE][SIZE]);
void displayBoard(char board[SIZE][SIZE]);
int checkWin(char board[SIZE][SIZE], char player);
int isFull(char board[SIZE][SIZE]);
void playerMove(char board[SIZE][SIZE]);
void aiMove(char board[SIZE][SIZE]);
int minimax(char board[SIZE][SIZE], int depth, int isMaximizing);
int bestMove(char board[SIZE][SIZE]);

int main() {
    char board[SIZE][SIZE];
    initializeBoard(board);
    displayBoard(board);

    while (1) {
        playerMove(board);
        displayBoard(board);
        if (checkWin(board, PLAYER)) {
            printf("Player wins!\n");
            break;
        }
        if (isFull(board)) {
            printf("It's a draw!\n");
            break;
        }

        aiMove(board);
        displayBoard(board);
        if (checkWin(board, AI)) {
            printf("AI wins!\n");
            break;
        }
        if (isFull(board)) {
            printf("It's a draw!\n");
            break;
        }
    }

    return 0;
}

// Initialize the game board
void initializeBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            board[i][j] = EMPTY;
}

// Display the game board
void displayBoard(char board[SIZE][SIZE]) {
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

// Check if a player has won
int checkWin(char board[SIZE][SIZE], char player) {
    for (int i = 0; i < SIZE; i++) {
        if ((board[i][0] == player && board[i][1] == player && board[i][2] == player) ||
            (board[0][i] == player && board[1][i] == player && board[2][i] == player))
            return 1;
    }

    if ((board[0][0] == player && board[1][1] == player && board[2][2] == player) ||
        (board[0][2] == player && board[1][1] == player && board[2][0] == player))
        return 1;

    return 0;
}

// Check if the board is full
int isFull(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (board[i][j] == EMPTY)
                return 0;
    return 1;
}

// Player makes a move
void playerMove(char board[SIZE][SIZE]) {
    int x, y;
    while (1) {
        printf("Enter your move (row and column): ");
        scanf("%d %d", &x, &y);
        if (x >= 0 && x < SIZE && y >= 0 && y < SIZE && board[x][y] == EMPTY) {
            board[x][y] = PLAYER;
            break;
        } else {
            printf("Invalid move! Try again.\n");
        }
    }
}

// AI makes a move using the Minimax algorithm
void aiMove(char board[SIZE][SIZE]) {
    int move = bestMove(board);
    board[move / SIZE][move % SIZE] = AI;
    printf("AI placed O in position %d\n", move);
}

// Find the best move for the AI using Minimax
int bestMove(char board[SIZE][SIZE]) {
    int bestVal = -1000;
    int move = -1;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = AI;
                int moveVal = minimax(board, 0, 0);
                board[i][j] = EMPTY;

                if (moveVal > bestVal) {
                    move = i * SIZE + j;
                    bestVal = moveVal;
                }
            }
        }
    }
    return move;
}

// Minimax algorithm
int minimax(char board[SIZE][SIZE], int depth, int isMaximizing) {
    if (checkWin(board, AI)) return 10 - depth;
    if (checkWin(board, PLAYER)) return depth - 10;
    if (isFull(board)) return 0;

    if (isMaximizing) {
        int bestVal = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = AI;
                    bestVal = (bestVal > minimax(board, depth + 1, 0)) ? bestVal : minimax(board, depth + 1, 0);
                    board[i][j] = EMPTY;
                }
            }
        }
        return bestVal;
    } else {
        int bestVal = 1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = PLAYER;
                    bestVal = (bestVal < minimax(board, depth + 1, 1)) ? bestVal : minimax(board, depth + 1, 1);
                    board[i][j] = EMPTY;
                }
            }
        }
        return bestVal;
    }
}