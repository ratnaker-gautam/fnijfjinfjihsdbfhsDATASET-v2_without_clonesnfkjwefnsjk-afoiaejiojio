//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>

#define EMPTY ' '
#define PLAYER 'X'
#define AI 'O'
#define SIZE 3

void initializeBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; ++i)
        for (int j = 0; j < SIZE; ++j)
            board[i][j] = EMPTY;
}

void printBoard(char board[SIZE][SIZE], int shift) {
    system("clear||cls");
    printf("Current Board (Shift: %d):\n", shift);
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int displayIndex = (j + shift) % SIZE;
            printf(" %c ", board[i][displayIndex]);
            if (j < SIZE - 1) printf("|");
        }
        printf("\n");
        if (i < SIZE - 1) {
            for (int j = 0; j < SIZE; j++) printf("--- ");
            printf("\n");
        }
    }
}

int checkWinner(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != EMPTY) 
            return (board[i][0] == PLAYER) ? 10 : -10;
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[0][i] != EMPTY) 
            return (board[0][i] == PLAYER) ? 10 : -10;
    }
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != EMPTY) 
        return (board[0][0] == PLAYER) ? 10 : -10;
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != EMPTY) 
        return (board[0][2] == PLAYER) ? 10 : -10;
    return 0;
}

int minimax(char board[SIZE][SIZE], int depth, int isMaximizing) {
    int score = checkWinner(board);
    if (score == 10) return score - depth;
    if (score == -10) return score + depth;
    int movesAvailable = 0;

    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (board[i][j] == EMPTY) movesAvailable++;

    if (movesAvailable == 0) return 0; 

    if (isMaximizing) {
        int best = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = AI;
                    best = (best > minimax(board, depth + 1, 0)) ? best : minimax(board, depth + 1, 0);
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
                    best = (best < minimax(board, depth + 1, 1)) ? best : minimax(board, depth + 1, 1);
                    board[i][j] = EMPTY;
                }
            }
        }
        return best;
    }
}

void makeBestMove(char board[SIZE][SIZE]) {
    int bestVal = -1000;
    int bestMove[2] = {-1, -1};

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = AI;
                int moveVal = minimax(board, 0, 0);
                board[i][j] = EMPTY;
                if (moveVal > bestVal) {
                    bestMove[0] = i;
                    bestMove[1] = j;
                    bestVal = moveVal;
                }
            }
        }
    }
    board[bestMove[0]][bestMove[1]] = AI;
}

int main() {
    char board[SIZE][SIZE];
    int shift = 0, row, col;

    initializeBoard(board);
    while (1) {
        printBoard(board, shift);
        printf("Enter your move (row and column): ");
        scanf("%d %d", &row, &col);
        if (row >= 0 && row < SIZE && col >= 0 && col < SIZE && board[row][col] == EMPTY) {
            board[row][col] = PLAYER;
            if (checkWinner(board) != 0) break;
            makeBestMove(board);
            if (checkWinner(board) != 0) break;
            shift = (shift + 1) % SIZE; // Shift the display
        } else {
            printf("Invalid move. Try again.\n");
        }
    }

    printBoard(board, shift);
    int result = checkWinner(board);
    if (result == 10) {
        printf("You win!\n");
    } else {
        printf("AI wins!\n");
    }
    return 0;
}