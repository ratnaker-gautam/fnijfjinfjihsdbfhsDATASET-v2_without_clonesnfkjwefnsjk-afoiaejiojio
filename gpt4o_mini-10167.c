//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 3

void initializeBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            board[i][j] = ' ';
}

void printBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        printf(" %c | %c | %c \n", board[i][0], board[i][1], board[i][2]);
        if (i < SIZE - 1) {
            printf("---|---|---\n");
        }
    }
}

int checkWin(char board[SIZE][SIZE], char player) {
    for (int i = 0; i < SIZE; i++) {
        if ((board[i][0] == player && board[i][1] == player && board[i][2] == player) ||
            (board[0][i] == player && board[1][i] == player && board[2][i] == player)) {
            return 1;
        }
    }
    if ((board[0][0] == player && board[1][1] == player && board[2][2] == player) ||
        (board[0][2] == player && board[1][1] == player && board[2][0] == player)) {
        return 1;
    }
    return 0;
}

int checkDraw(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (board[i][j] == ' ')
                return 0; // empty space found
    return 1; // no empty space
}

void playerMove(char board[SIZE][SIZE]) {
    int row, col;
    while (1) {
        printf("Enter your move (row and column): ");
        scanf("%d%d", &row, &col);
        if (row >= 0 && row < SIZE && col >= 0 && col < SIZE && board[row][col] == ' ') {
            board[row][col] = 'X';
            break;
        } else {
            printf("Invalid move! Try again.\n");
        }
    }
}

void aiMove(char board[SIZE][SIZE]) {
    int row, col;
    
    // Check for a winning move
    for (row = 0; row < SIZE; row++) {
        for (col = 0; col < SIZE; col++) {
            if (board[row][col] == ' ') {
                board[row][col] = 'O';
                if (checkWin(board, 'O')) {
                    return; // Win move found
                }
                board[row][col] = ' '; // Undo move
            }
        }
    }

    // Block opponent's winning move
    for (row = 0; row < SIZE; row++) {
        for (col = 0; col < SIZE; col++) {
            if (board[row][col] == ' ') {
                board[row][col] = 'X';
                if (checkWin(board, 'X')) {
                    board[row][col] = 'O'; // Block the player's win
                    return;
                }
                board[row][col] = ' '; // Undo move
            }
        }
    }

    // Choose a random move
    do {
        row = rand() % SIZE;
        col = rand() % SIZE;
    } while (board[row][col] != ' ');

    board[row][col] = 'O';
}

int main() {
    char board[SIZE][SIZE];
    int gameOver = 0;

    srand(time(0)); // Seed random number generator
    initializeBoard(board);

    printf("Welcome to Tic Tac Toe!\n");
    printBoard(board);

    while (!gameOver) {
        playerMove(board);
        printBoard(board);
        if (checkWin(board, 'X')) {
            printf("Congratulations! You win!\n");
            gameOver = 1;
            break;
        }
        
        if (checkDraw(board)) {
            printf("It's a draw!\n");
            gameOver = 1;
            break;
        }

        printf("AI's turn:\n");
        aiMove(board);
        printBoard(board);
        if (checkWin(board, 'O')) {
            printf("AI wins! Better luck next time.\n");
            gameOver = 1;
            break;
        }

        if (checkDraw(board)) {
            printf("It's a draw!\n");
            gameOver = 1;
            break;
        }
    }
    return 0;
}