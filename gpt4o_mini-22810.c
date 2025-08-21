//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 3 // Size of the Tic Tac Toe board
#define PLAYER 'X' // Player symbol
#define AI 'O' // AI symbol
#define EMPTY ' ' // Empty cell

char board[SIZE][SIZE];

void initializeBoard() {
    for(int i = 0; i < SIZE; ++i)
        for(int j = 0; j < SIZE; ++j)
            board[i][j] = EMPTY;
}

void printBoard() {
    printf("\n");
    for(int i = 0; i < SIZE; ++i) {
        for(int j = 0; j < SIZE; ++j) {
            printf(" %c ", board[i][j]);
            if(j < SIZE - 1) printf("|");
        }
        printf("\n");
        if(i < SIZE - 1) {
            for(int k = 0; k < SIZE; ++k) {
                printf("---");
                if(k < SIZE - 1) printf("+");
            }
            printf("\n");
        }
    }
    printf("\n");
}

int isWinning(char symbol) {
    for(int i = 0; i < SIZE; ++i) {
        if((board[i][0] == symbol && board[i][1] == symbol && board[i][2] == symbol) ||
           (board[0][i] == symbol && board[1][i] == symbol && board[2][i] == symbol))
            return 1;
    }
    if((board[0][0] == symbol && board[1][1] == symbol && board[2][2] == symbol) ||
       (board[0][2] == symbol && board[1][1] == symbol && board[2][0] == symbol))
        return 1;
    return 0;
}

int isBoardFull() {
    for(int i = 0; i < SIZE; ++i)
        for(int j = 0; j < SIZE; ++j)
            if(board[i][j] == EMPTY) return 0;
    return 1;
}

void playerMove() {
    int row, col;
    while(1) {
        printf("Enter your move (row and column): ");
        scanf("%d %d", &row, &col);
        if(row >= 0 && row < SIZE && col >= 0 && col < SIZE && board[row][col] == EMPTY) {
            board[row][col] = PLAYER;
            break;
        }
        printf("Invalid Move! Try again.\n");
    }
}

void aiMove() {
    int bestScore = -1000, moveRow = -1, moveCol = -1;

    for(int i = 0; i < SIZE; ++i) {
        for(int j = 0; j < SIZE; ++j) {
            if(board[i][j] == EMPTY) {
                board[i][j] = AI;
                int score = minimax(0, 0);
                board[i][j] = EMPTY;
                if(score > bestScore) {
                    bestScore = score;
                    moveRow = i;
                    moveCol = j;
                }
            }
        }
    }
    board[moveRow][moveCol] = AI;
}

int minimax(int depth, int isMaximizing) {
    if(isWinning(AI)) return 10 - depth;
    if(isWinning(PLAYER)) return depth - 10;
    if(isBoardFull()) return 0;
    
    if(isMaximizing) {
        int bestScore = -1000;
        for(int i = 0; i < SIZE; ++i) {
            for(int j = 0; j < SIZE; ++j) {
                if(board[i][j] == EMPTY) {
                    board[i][j] = AI;
                    int score = minimax(depth + 1, 0);
                    board[i][j] = EMPTY;
                    bestScore = score > bestScore ? score : bestScore;
                }
            }
        }
        return bestScore;
    } else {
        int bestScore = 1000;
        for(int i = 0; i < SIZE; ++i) {
            for(int j = 0; j < SIZE; ++j) {
                if(board[i][j] == EMPTY) {
                    board[i][j] = PLAYER;
                    int score = minimax(depth + 1, 1);
                    board[i][j] = EMPTY;
                    bestScore = score < bestScore ? score : bestScore;
                }
            }
        }
        return bestScore;
    }
}

int main() {
    srand(time(0));
    initializeBoard();
    
    printf("Welcome to Tic Tac Toe!\n");
    printBoard();

    while(1) {
        playerMove();
        printBoard();
        if(isWinning(PLAYER)) {
            printf("Congratulations! You win!\n");
            break;
        }
        if(isBoardFull()) {
            printf("It's a draw!\n");
            break;
        }
        aiMove();
        printBoard();
        if(isWinning(AI)) {
            printf("AI wins! Better luck next time.\n");
            break;
        }
        if(isBoardFull()) {
            printf("It's a draw!\n");
            break;
        }
    }
    
    return 0;
}