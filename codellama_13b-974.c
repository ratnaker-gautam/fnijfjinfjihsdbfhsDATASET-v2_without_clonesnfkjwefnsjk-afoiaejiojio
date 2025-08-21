//Code Llama-13B DATASET v1.0 Category: Table Game ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 6
#define COLS 7

// Function to generate a random number between 1 and 10
int getRandomNumber() {
    return rand() % 10 + 1;
}

// Function to display the game board
void displayBoard(int board[ROWS][COLS]) {
    printf("  1 2 3 4 5 6 7\n");
    for (int i = 0; i < ROWS; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < COLS; j++) {
            printf("%c ", board[i][j] == 0 ? ' ' : board[i][j]);
        }
        printf("\n");
    }
}

// Function to check if the game is over
int checkGameOver(int board[ROWS][COLS]) {
    // Check if any player has won
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == 1) {
                // Check the horizontal
                if (board[i][j + 1] == 1 && board[i][j + 2] == 1 && board[i][j + 3] == 1) {
                    return 1;
                }
                // Check the vertical
                if (board[i + 1][j] == 1 && board[i + 2][j] == 1 && board[i + 3][j] == 1) {
                    return 1;
                }
                // Check the diagonal
                if (board[i + 1][j + 1] == 1 && board[i + 2][j + 2] == 1 && board[i + 3][j + 3] == 1) {
                    return 1;
                }
                // Check the reverse diagonal
                if (board[i + 1][j - 1] == 1 && board[i + 2][j - 2] == 1 && board[i + 3][j - 3] == 1) {
                    return 1;
                }
            }
        }
    }
    // Check if all the positions are filled
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == 0) {
                return 0;
            }
        }
    }
    return -1;
}

// Function to make a move
void makeMove(int board[ROWS][COLS], int player) {
    // Generate a random number between 1 and 40
    int randomNumber = getRandomNumber();
    // Check if the number is already taken
    while (board[randomNumber / COLS][randomNumber % COLS] != 0) {
        randomNumber = getRandomNumber();
    }
    // Place the marker
    board[randomNumber / COLS][randomNumber % COLS] = player;
}

// Main function
int main() {
    // Initialize the board
    int board[ROWS][COLS] = {0};
    // Set the seed for the random number generator
    srand(time(NULL));
    // Play the game
    int player = 1;
    int gameOver = 0;
    while (!gameOver) {
        // Display the board
        displayBoard(board);
        // Make a move
        makeMove(board, player);
        // Check if the game is over
        gameOver = checkGameOver(board);
        // Switch player
        player = player == 1 ? 2 : 1;
    }
    // Display the result
    printf("Game over! Player %d wins!\n", player);
    return 0;
}