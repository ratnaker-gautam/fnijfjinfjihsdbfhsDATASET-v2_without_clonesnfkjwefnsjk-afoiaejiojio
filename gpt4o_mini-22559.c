//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: optimized
#include <stdio.h>
#include <stdlib.h>

#define SIZE 3
#define EMPTY ' '
#define PLAYER 'X'
#define AI 'O'

// Function prototypes
void initializeBoard(char board[SIZE][SIZE]);
void printBoard(char board[SIZE][SIZE]);
int checkWinner(char board[SIZE][SIZE]);
int minimax(char board[SIZE][SIZE], int isMaximizing);
int isMovesLeft(char board[SIZE][SIZE]);
void aiMove(char board[SIZE][SIZE]);
int getRandomMove(char board[SIZE][SIZE]);

int main() {
    char board[SIZE][SIZE];
    initializeBoard(board);
    int winner = 0;

    while (winner == 0 && isMovesLeft(board)) {
        printBoard(board);

        // Player move
        int row, col;
        printf("Enter your move (row and column): ");
        scanf("%d %d", &row, &col);
        row--; col--; // Convert to 0-based index

        if (row < 0 || row >= SIZE || col < 0 || col >= SIZE || board[row][col] != EMPTY) {
            printf("Invalid move! Try again.\n");
            continue;
        }

        board[row][col] = PLAYER;

        // Check for winner
        winner = checkWinner(board);
        if (winner != 0 || !isMovesLeft(board)) break;

        // AI move
        aiMove(board);
        winner = checkWinner(board);
    }

    printBoard(board);
    if (winner == PLAYER) {
        printf("Congratulations! You win!\n");
    } else if (winner == AI) {
        printf("AI wins! Better luck next time.\n");
    } else {
        printf("It's a draw!\n");
    }

    return 0;
}

void initializeBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = EMPTY;
        }
    }
}

void printBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf(" %c ", board[i][j]);
            if (j < SIZE - 1) printf("|");
        }
        printf("\n");
        if (i < SIZE - 1) {
            for (int k = 0; k < SIZE; k++) {
                printf("---");
                if (k < SIZE - 1) printf("+");
            }
            printf("\n");
        }
    }
}

int checkWinner(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != EMPTY) 
            return board[i][0];
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[0][i] != EMPTY) 
            return board[0][i];
    }
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != EMPTY) 
        return board[0][0];
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != EMPTY) 
        return board[0][2];
    return 0;
}

int minimax(char board[SIZE][SIZE], int isMaximizing) {
    int score = checkWinner(board);
    if (score == AI) return 1;
    if (score == PLAYER) return -1;
    if (!isMovesLeft(board)) return 0;

    if (isMaximizing) {
        int bestScore = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = AI;
                    int currentScore = minimax(board, 0);
                    board[i][j] = EMPTY;
                    bestScore = (currentScore > bestScore) ? currentScore : bestScore;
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
                    int currentScore = minimax(board, 1);
                    board[i][j] = EMPTY;
                    bestScore = (currentScore < bestScore) ? currentScore : bestScore;
                }
            }
        }
        return bestScore;
    }
}

int isMovesLeft(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (board[i][j] == EMPTY)
                return 1;
    return 0;
}

void aiMove(char board[SIZE][SIZE]) {
    int bestVal = -1000;
    int bestMoveRow = -1, bestMoveCol = -1;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = AI;
                int moveVal = minimax(board, 0);
                board[i][j] = EMPTY;
                if (moveVal > bestVal) {
                    bestMoveRow = i;
                    bestMoveCol = j;
                    bestVal = moveVal;
                }
            }
        }
    }
    if (bestMoveRow != -1 && bestMoveCol != -1) {
        board[bestMoveRow][bestMoveCol] = AI;
    }
}