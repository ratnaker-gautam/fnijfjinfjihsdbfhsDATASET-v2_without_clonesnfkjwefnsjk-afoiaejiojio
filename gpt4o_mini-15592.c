//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: realistic
#include <stdio.h>
#include <stdlib.h>

#define PLAYER 'X'
#define AI 'O'
#define EMPTY ' '
#define SIZE 3

void initializeBoard(char board[SIZE][SIZE]);
void printBoard(char board[SIZE][SIZE]);
int isBoardFull(char board[SIZE][SIZE]);
int checkWinner(char board[SIZE][SIZE]);
int minimax(char board[SIZE][SIZE], int depth, int isMaximizing);
void makeMove(char board[SIZE][SIZE], int row, int col, char player);
typedef struct Move {
    int row;
    int col;
} Move;

int main() {
    char board[SIZE][SIZE];
    initializeBoard(board);
    int currentPlayer = 1; // 1 for Player, -1 for AI

    while (1) {
        printBoard(board);
        int winner = checkWinner(board);
        if (winner == 1) {
            printf("Player wins!\n");
            break;
        } else if (winner == -1) {
            printf("AI wins!\n");
            break;
        } else if (isBoardFull(board)) {
            printf("It's a draw!\n");
            break;
        }

        if (currentPlayer == 1) {
            int row, col;
            printf("Enter your move (row and column): ");
            scanf("%d %d", &row, &col);
            if (row < 0 || col < 0 || row >= SIZE || col >= SIZE || board[row][col] != EMPTY) {
                printf("Invalid move! Try again.\n");
                continue;
            }
            makeMove(board, row, col, PLAYER);
            currentPlayer = -1;
        } else {
            int bestScore = -1000;
            Move bestMove = {-1, -1};
            for (int i = 0; i < SIZE; i++) {
                for (int j = 0; j < SIZE; j++) {
                    if (board[i][j] == EMPTY) {
                        board[i][j] = AI;
                        int score = minimax(board, 0, 0);
                        board[i][j] = EMPTY;

                        if (score > bestScore) {
                            bestScore = score;
                            bestMove.row = i;
                            bestMove.col = j;
                        }
                    }
                }
            }
            makeMove(board, bestMove.row, bestMove.col, AI);
            currentPlayer = 1;
        }
    }

    printBoard(board);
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
            for (int j = 0; j < SIZE - 1; j++) {
                printf("---");
                if (j < SIZE - 2) printf("+");
            }
            printf("\n");
        }
    }
}

int isBoardFull(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) {
                return 0;
            }
        }
    }
    return 1;
}

int checkWinner(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == board[i][1] && board[i][0] == board[i][2] && board[i][0] != EMPTY) {
            return (board[i][0] == PLAYER) ? 1 : -1;
        }
        if (board[0][i] == board[1][i] && board[0][i] == board[2][i] && board[0][i] != EMPTY) {
            return (board[0][i] == PLAYER) ? 1 : -1;
        }
    }
    if (board[0][0] == board[1][1] && board[0][0] == board[2][2] && board[0][0] != EMPTY) {
        return (board[0][0] == PLAYER) ? 1 : -1;
    }
    if (board[0][2] == board[1][1] && board[0][2] == board[2][0] && board[0][2] != EMPTY) {
        return (board[0][2] == PLAYER) ? 1 : -1;
    }
    return 0;
}

int minimax(char board[SIZE][SIZE], int depth, int isMaximizing) {
    int score = checkWinner(board);
    if (score == 1) return -10 + depth; // Player wins
    if (score == -1) return 10 - depth; // AI wins
    if (isBoardFull(board)) return 0; // Draw

    if (isMaximizing) {
        int bestScore = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = AI;
                    bestScore = fmax(bestScore, minimax(board, depth + 1, 0));
                    board[i][j] = EMPTY;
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
                    bestScore = fmin(bestScore, minimax(board, depth + 1, 1));
                    board[i][j] = EMPTY;
                }
            }
        }
        return bestScore;
    }
}

void makeMove(char board[SIZE][SIZE], int row, int col, char player) {
    board[row][col] = player;
}