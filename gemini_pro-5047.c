//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define SIZE 4

// Function to initialize the game board
void initBoard(int board[][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = 0;
        }
    }
}

// Function to print the game board
void printBoard(int board[][SIZE]) {
    int i, j;
    printf("  ");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", i + 1);
    }
    printf("\n");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", i + 1);
        for (j = 0; j < SIZE; j++) {
            if (board[i][j] == 0) {
                printf("  ");
            } else {
                printf("%d ", board[i][j]);
            }
        }
        printf("\n");
    }
}

// Function to get the player's move
void getMove(int *row, int *col) {
    printf("Enter the row and column of the card you want to flip (1-4): ");
    scanf("%d %d", row, col);
    *row -= 1;
    *col -= 1;
}

// Function to check if the player has won
int checkWin(int board[][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (board[i][j] == 0) {
                return 0;
            }
        }
    }
    return 1;
}

// Main function
int main() {
    int board[SIZE][SIZE];
    int i, j, row, col, count = 0;
    srand(time(NULL));

    // Initialize the game board
    initBoard(board);

    // Place the pairs of cards randomly on the board
    for (i = 0; i < SIZE * SIZE / 2; i++) {
        row = rand() % SIZE;
        col = rand() % SIZE;
        while (board[row][col] != 0) {
            row = rand() % SIZE;
            col = rand() % SIZE;
        }
        board[row][col] = i + 1;
        row = rand() % SIZE;
        col = rand() % SIZE;
        while (board[row][col] != 0) {
            row = rand() % SIZE;
            col = rand() % SIZE;
        }
        board[row][col] = i + 1;
    }

    // Print the game board
    printBoard(board);

    // Get the player's move
    getMove(&row, &col);

    // Flip the card
    board[row][col] = -board[row][col];

    // Print the game board
    printBoard(board);

    // Check if the player has won
    if (checkWin(board)) {
        printf("Congratulations! You won the game in %d moves.\n", count);
    } else {
        printf("Sorry, you lost the game.\n");
    }

    return 0;
}