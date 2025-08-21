//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 3
#define EMPTY ' '
#define PLAYER 'X'
#define AI 'O'

void printBoard(char board[SIZE][SIZE]);
int checkWin(char board[SIZE][SIZE]);
int isBoardFull(char board[SIZE][SIZE]);
void playerMove(char board[SIZE][SIZE]);
void aiMove(char board[SIZE][SIZE]);
int minimax(char board[SIZE][SIZE], int depth, int isMax);
int bestMove(char board[SIZE][SIZE]);

int main() {
    char board[SIZE][SIZE] = {{EMPTY, EMPTY, EMPTY},
                               {EMPTY, EMPTY, EMPTY},
                               {EMPTY, EMPTY, EMPTY}};

    printf("Welcome to Tic Tac Toe!\n");
    printf("You are 'X' and the AI is 'O'.\n");
    printf("To make your move, enter row and column (0, 1 or 2) separated by space.\n");

    while (1) {
        printBoard(board);
        if (checkWin(board) == PLAYER) {
            printf("Congratulations! You win!\n");
            break;
        }
        if (isBoardFull(board)) {
            printf("It's a draw!\n");
            break;
        }
        
        playerMove(board);
        if (checkWin(board) == PLAYER) {
            printBoard(board);
            printf("Congratulations! You win!\n");
            break;
        }
        if (isBoardFull(board)) {
            printBoard(board);
            printf("It's a draw!\n");
            break;
        }

        aiMove(board);
        if (checkWin(board) == AI) {
            printBoard(board);
            printf("AI wins! Better luck next time.\n");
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
            if (j < SIZE - 1) printf("|");
        }
        printf("\n");
        if (i < SIZE - 1) {
            printf("---|---|---\n");
        }
    }
    printf("\n");
}

int checkWin(char board[SIZE][SIZE]) {
    // Check rows and columns 
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != EMPTY)
            return (board[i][0] == PLAYER) ? PLAYER : AI;
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[0][i] != EMPTY)
            return (board[0][i] == PLAYER) ? PLAYER : AI;
    }

    // Check diagonals
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != EMPTY)
        return (board[0][0] == PLAYER) ? PLAYER : AI;
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != EMPTY)
        return (board[0][2] == PLAYER) ? PLAYER : AI;

    return 0; // No winner
}

int isBoardFull(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (board[i][j] == EMPTY) return 0;
    return 1; // Board is full
}

void playerMove(char board[SIZE][SIZE]) {
    int row, col;
    while (1) {
        printf("Enter your move (row and column): ");
        scanf("%d %d", &row, &col);
        if (row >= 0 && row < SIZE && col >= 0 && col < SIZE && board[row][col] == EMPTY) {
            board[row][col] = PLAYER;
            break;
        } else {
            printf("Invalid move. Try again.\n");
        }
    }
}

void aiMove(char board[SIZE][SIZE]) {
    int move = bestMove(board);
    if (move != -1) {
        int row = move / SIZE;
        int col = move % SIZE;
        board[row][col] = AI;
        printf("AI chooses position (%d, %d)\n", row, col);
    }
}

int minimax(char board[SIZE][SIZE], int depth, int isMax) {
    int score = checkWin(board);
    if (score == AI) return 10 - depth;
    else if (score == PLAYER) return depth - 10;
    if (isBoardFull(board)) return 0;

    if (isMax) {
        int best = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = AI;
                    best = fmax(best, minimax(board, depth + 1, !isMax));
                    board[i][j] = EMPTY;
                }
            }
        }
        return best;
    } else {
        int best = 1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = PLAYER;
                    best = fmin(best, minimax(board, depth + 1, !isMax));
                    board[i][j] = EMPTY;
                }
            }
        }
        return best;
    }
}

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