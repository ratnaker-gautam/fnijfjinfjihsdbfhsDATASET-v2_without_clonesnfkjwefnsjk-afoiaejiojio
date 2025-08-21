//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 8

// Function to initialize the game board with random values
void initBoard(int board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

// Function to print the game board
void printBoard(int board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a move is valid
int checkMove(int board[SIZE][SIZE], int row, int col) {
    int count = 0;
    for (int i = row - 1; i <= row + 1; i++) {
        for (int j = col - 1; j <= col + 1; j++) {
            if (board[i][j] == 1) {
                count++;
            }
        }
    }
    return count == 1;
}

// Function to check if the game is over
int checkGameOver(int board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == 0) {
                return 0;
            }
        }
    }
    return 1;
}

// Function to play the game
void playGame(int board[SIZE][SIZE]) {
    int player = 1;
    int row, col;

    srand(time(NULL));
    initBoard(board);
    printBoard(board);

    while (1) {
        printf("Player %d's turn\n", player);
        printf("Enter row and column: ");
        scanf("%d %d", &row, &col);

        if (!checkMove(board, row, col)) {
            printf("Invalid move\n");
            continue;
        }

        board[row][col] = player;
        printBoard(board);

        if (checkGameOver(board)) {
            printf("Player %d wins!\n", player);
            break;
        }

        player = (player % 2)? 1 : 2;
    }
}

int main() {
    int board[SIZE][SIZE];
    playGame(board);
    return 0;
}