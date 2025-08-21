//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>

#define SIZE 3
#define EMPTY '.'
#define PLAYER 'X'
#define AI 'O'

void displayBoard(char board[SIZE][SIZE]);
int checkWin(char board[SIZE][SIZE], char player);
int checkDraw(char board[SIZE][SIZE]);
void playerMove(char board[SIZE][SIZE]);
void aiMove(char board[SIZE][SIZE]);
int minimax(char board[SIZE][SIZE], int depth, int isMaximizing);
int findBestMove(char board[SIZE][SIZE]);

int main(void) {
    char board[SIZE][SIZE] = {
        {EMPTY, EMPTY, EMPTY},
        {EMPTY, EMPTY, EMPTY},
        {EMPTY, EMPTY, EMPTY}
    };

    printf("Welcome to the Mysteries of Tic Tac Toe!\n");
    displayBoard(board);

    while (1) {
        playerMove(board);
        displayBoard(board);
        if (checkWin(board, PLAYER)) {
            printf("Elementary, my dear player! You have emerged victorious!\n");
            break;
        }
        if (checkDraw(board)) {
            printf("Ah, a stalemate! How dreadfully intriguing!\n");
            break;
        }

        aiMove(board);
        displayBoard(board);
        if (checkWin(board, AI)) {
            printf("Alas! The cunning AI has outwitted you.\n");
            break;
        }
        if (checkDraw(board)) {
            printf("Ah, a stalemate! How dreadfully intriguing!\n");
            break;
        }
    }
    
    return 0;
}

void displayBoard(char board[SIZE][SIZE]) {
    printf("\nCurrent Board:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

void playerMove(char board[SIZE][SIZE]) {
    int row, col;
    while (1) {
        printf("Enter your move (row and column [0, 1, 2]): ");
        scanf("%d %d", &row, &col);
        if (row >= 0 && row < SIZE && col >= 0 && col < SIZE && board[row][col] == EMPTY) {
            board[row][col] = PLAYER;
            break;
        } else {
            printf("Why, that space is already taken or invalid! Try again!\n");
        }
    }
}

void aiMove(char board[SIZE][SIZE]) {
    int bestMove = findBestMove(board);
    board[bestMove / SIZE][bestMove % SIZE] = AI;
    printf("The AI has made its move at position %d\n", bestMove);
}

int findBestMove(char board[SIZE][SIZE]) {
    int bestValue = -1000;
    int bestMove = -1;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = AI;
                int moveValue = minimax(board, 0, 0);
                board[i][j] = EMPTY;
                if (moveValue > bestValue) {
                    bestMove = i * SIZE + j;
                    bestValue = moveValue;
                }
            }
        }
    }
    return bestMove;
}

int minimax(char board[SIZE][SIZE], int depth, int isMaximizing) {
    if (checkWin(board, AI)) return 10 - depth;
    if (checkWin(board, PLAYER)) return depth - 10;
    if (checkDraw(board)) return 0;

    if (isMaximizing) {
        int bestValue = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = AI;
                    bestValue = (bestValue > minimax(board, depth + 1, 0)) ? bestValue : minimax(board, depth + 1, 0);
                    board[i][j] = EMPTY;
                }
            }
        }
        return bestValue;
    } else {
        int bestValue = 1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = PLAYER;
                    bestValue = (bestValue < minimax(board, depth + 1, 1)) ? bestValue : minimax(board, depth + 1, 1);
                    board[i][j] = EMPTY;
                }
            }
        }
        return bestValue;
    }
}

int checkWin(char board[SIZE][SIZE], char player) {
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player) return 1;
        if (board[0][i] == player && board[1][i] == player && board[2][i] == player) return 1;
    }
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player) return 1;
    if (board[0][2] == player && board[1][1] == player && board[2][0] == player) return 1;
    return 0;
}

int checkDraw(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) return 0;
        }
    }
    return 1;
}