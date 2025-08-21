//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>

#define SIZE 3
#define EMPTY ' '
#define PLAYER 'X'
#define AI 'O'

void initializeBoard(char board[SIZE][SIZE]) {
    for(int i = 0; i < SIZE; i++) {
        for(int j = 0; j < SIZE; j++) {
            board[i][j] = EMPTY;
        }
    }
}

void displayBoard(char board[SIZE][SIZE]) {
    printf("\n");
    for(int i = 0; i < SIZE; i++) {
        for(int j = 0; j < SIZE; j++) {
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

int checkWin(char board[SIZE][SIZE], char player) {
    // Check rows and columns
    for(int i = 0; i < SIZE; i++) {
        if ((board[i][0] == player && board[i][1] == player && board[i][2] == player) ||
            (board[0][i] == player && board[1][i] == player && board[2][i] == player)) {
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

int checkDraw(char board[SIZE][SIZE]) {
    for(int i = 0; i < SIZE; i++) {
        for(int j = 0; j < SIZE; j++) {
            if(board[i][j] == EMPTY) { 
                return 0;
            }
        }
    }
    return 1;
}

void playerMove(char board[SIZE][SIZE]) {
    int row, col;
    printf("Player's turn (X)! Enter row and column numbers (0, 1, or 2) separated by a space: ");
    scanf("%d %d", &row, &col);
    while(row < 0 || row >= SIZE || col < 0 || col >= SIZE || board[row][col] != EMPTY) {
        printf("Invalid move! Try again: ");
        scanf("%d %d", &row, &col);
    }
    board[row][col] = PLAYER;
}

void aiMove(char board[SIZE][SIZE]) {
    int moveRow = -1, moveCol = -1;

    // AI strategy to win or block the player
    for(int i = 0; i < SIZE; i++) {
        for(int j = 0; j < SIZE; j++) {
            if(board[i][j] == EMPTY) {
                board[i][j] = AI;
                if(checkWin(board, AI)) {
                    return;
                } 
                board[i][j] = EMPTY;
            }
        }
    }

    // Block player's winning move
    for(int i = 0; i < SIZE; i++) {
        for(int j = 0; j < SIZE; j++) {
            if(board[i][j] == EMPTY) {
                board[i][j] = PLAYER;
                if(checkWin(board, PLAYER)) {
                    board[i][j] = AI;
                    return;
                }
                board[i][j] = EMPTY;
            }
        }
    }

    // If no winning move, pick a random empty square
    do {
        moveRow = rand() % SIZE;
        moveCol = rand() % SIZE;
    } while(board[moveRow][moveCol] != EMPTY);

    board[moveRow][moveCol] = AI;
}

int main() {
    char board[SIZE][SIZE];
    initializeBoard(board);
    printf("Welcome to the Enchanted Tic Tac Toe!\n");
    displayBoard(board);

    while(1) {
        playerMove(board);
        displayBoard(board);
        if(checkWin(board, PLAYER)) {
            printf("Player X wins! Hooray!\n");
            break;
        }
        if(checkDraw(board)) {
            printf("It's a draw! What a game!\n");
            break;
        }

        aiMove(board);
        displayBoard(board);
        if(checkWin(board, AI)) {
            printf("AI O wins! Well played!\n");
            break;
        }
        if(checkDraw(board)) {
            printf("It's a draw! What a suspense!\n");
            break;
        }
    }

    printf("Thank you for playing the Enchanted Tic Tac Toe! Goodbye!\n");
    return 0;
}