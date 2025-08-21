//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 3
#define EMPTY ' '
#define PLAYER 'X'
#define AI 'O'

void printBoard(char board[SIZE][SIZE]);
int checkWin(char board[SIZE][SIZE]);
void makeMove(char board[SIZE][SIZE], int row, int col, char player);
void aiMove(char board[SIZE][SIZE]);
int minimax(char board[SIZE][SIZE], int depth, int isMaximizing);
int isMovesLeft(char board[SIZE][SIZE]);
void getUserMove(char board[SIZE][SIZE]);

int main() {
    char board[SIZE][SIZE] = {
        {EMPTY, EMPTY, EMPTY},
        {EMPTY, EMPTY, EMPTY},
        {EMPTY, EMPTY, EMPTY}
    };
    
    int result = 0; // 0 = ongoing, 1 = user win, -1 = ai win, 2 = draw
    printf("Welcome to Tic Tac Toe!\n");

    while (result == 0) {
        printBoard(board);
        getUserMove(board);
        result = checkWin(board);
        
        if (result != 0) break; // check if the game has ended

        aiMove(board);
        result = checkWin(board);
    }

    printBoard(board);
    if (result == 1) {
        printf("Congratulations! You win!\n");
    } else if (result == -1) {
        printf("AI wins! Better luck next time!\n");
    } else {
        printf("It's a draw!\n");
    }
    
    return 0;
}

void printBoard(char board[SIZE][SIZE]) {
    printf("\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c", board[i][j]);
            if (j < SIZE - 1)
                printf("|");
        }
        printf("\n");
        if (i < SIZE - 1) {
            printf("-----\n");
        }
    }
    printf("\n");
}

void getUserMove(char board[SIZE][SIZE]) {
    int row, col;
    while (1) {
        printf("Enter your move (row and column between 1 and 3): ");
        scanf("%d %d", &row, &col);
        
        row--; // Adjust for 0-indexing
        col--;
        
        if (row >= 0 && row < SIZE && col >= 0 && col < SIZE && board[row][col] == EMPTY) {
            makeMove(board, row, col, PLAYER);
            break;
        } else {
            printf("Invalid move. Try again.\n");
        }
    }
}

void makeMove(char board[SIZE][SIZE], int row, int col, char player) {
    board[row][col] = player;
}

int checkWin(char board[SIZE][SIZE]) {
    // Check rows, columns, and diagonals
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != EMPTY) {
            return (board[i][0] == PLAYER) ? 1 : -1;
        }
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[0][i] != EMPTY) {
            return (board[0][i] == PLAYER) ? 1 : -1;
        }
    }
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != EMPTY) {
        return (board[0][0] == PLAYER) ? 1 : -1;
    }
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != EMPTY) {
        return (board[0][2] == PLAYER) ? 1 : -1;
    }
    
    return isMovesLeft(board) ? 0 : 2; // 0 = ongoing, 2 = draw
}

void aiMove(char board[SIZE][SIZE]) {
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
    
    makeMove(board, bestMove[0], bestMove[1], AI);
}

int minimax(char board[SIZE][SIZE], int depth, int isMaximizing) {
    int score = checkWin(board);
    if (score != 0)
        return score;

    if (isMovesLeft(board)) {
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
    
    return 0;
}

int isMovesLeft(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY)
                return 1;
        }
    }
    return 0;
}