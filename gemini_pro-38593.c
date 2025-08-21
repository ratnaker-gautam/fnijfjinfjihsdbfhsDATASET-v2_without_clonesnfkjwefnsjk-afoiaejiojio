//GEMINI-pro DATASET v1.0 Category: Game ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 8
#define K 4

// Function to create a random board
void createBoard(int board[N][N]) {
    srand(time(NULL));
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

// Function to print the board
void printBoard(int board[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a move is valid
int isValidMove(int board[N][N], int i, int j) {
    return i >= 0 && i < N && j >= 0 && j < N && board[i][j] == 0;
}

// Function to make a move
void makeMove(int board[N][N], int i, int j) {
    board[i][j] = 1;
}

// Function to check if the game is over
int isGameOver(int board[N][N]) {
    // Check if the player has won
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (board[i][j] == 0) {
                return 0;
            }
        }
    }

    // Check if the computer has won
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (board[i][j] == 1) {
                return 1;
            }
        }
    }

    // The game is a draw
    return -1;
}

// Function to play the game
void playGame() {
    // Create a board
    int board[N][N];
    createBoard(board);

    // Print the board
    printBoard(board);

    // Loop until the game is over
    while (isGameOver(board) == 0) {
        // Get the player's move
        int i, j;
        printf("Enter your move (i, j): ");
        scanf("%d %d", &i, &j);

        // Check if the move is valid
        if (!isValidMove(board, i, j)) {
            printf("Invalid move. Try again.\n");
            continue;
        }

        // Make the move
        makeMove(board, i, j);

        // Print the board
        printBoard(board);

        // Check if the player has won
        if (isGameOver(board) == 0) {
            // The player has not won. Make the computer's move.
            int i, j;
            do {
                i = rand() % N;
                j = rand() % N;
            } while (!isValidMove(board, i, j));

            makeMove(board, i, j);

            // Print the board
            printBoard(board);
        }
    }

    // The game is over. Print the result.
    if (isGameOver(board) == 1) {
        printf("The computer has won.\n");
    } else if (isGameOver(board) == -1) {
        printf("The game is a draw.\n");
    }
}

// Main function
int main() {
    playGame();
    return 0;
}