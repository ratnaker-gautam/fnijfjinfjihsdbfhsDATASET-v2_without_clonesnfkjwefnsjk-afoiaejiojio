//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 5
#define NUMBERS_PER_ROW 5

// Function to print the bingo board
void printBoard(int board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%d  ", board[i][j]);
        }
        printf("\n");
    }
}

// Function to check if the player has won
int checkWin(int board[BOARD_SIZE][BOARD_SIZE]) {
    // Check rows
    for (int i = 0; i < BOARD_SIZE; i++) {
        int count = 0;
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == -1) {
                count++;
            }
        }
        if (count == BOARD_SIZE) {
            return 1;
        }
    }

    // Check columns
    for (int i = 0; i < BOARD_SIZE; i++) {
        int count = 0;
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[j][i] == -1) {
                count++;
            }
        }
        if (count == BOARD_SIZE) {
            return 1;
        }
    }

    // Check diagonals
    int count1 = 0;
    int count2 = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i][i] == -1) {
            count1++;
        }
        if (board[i][BOARD_SIZE - i - 1] == -1) {
            count2++;
        }
    }
    if (count1 == BOARD_SIZE || count2 == BOARD_SIZE) {
        return 1;
    }

    return 0;
}

// Function to play the game
void playGame(int board[BOARD_SIZE][BOARD_SIZE]) {
    int number;
    int count = 0;

    // Seed the random number generator
    srand(time(NULL));

    // Continue playing until the player wins or all numbers have been drawn
    while (count < BOARD_SIZE * BOARD_SIZE) {
        // Generate a random number
        number = rand() % (BOARD_SIZE * BOARD_SIZE) + 1;

        // Check if the number has already been drawn
        int found = 0;
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                if (board[i][j] == number) {
                    found = 1;
                    break;
                }
            }
        }

        // If the number has not been drawn, mark it on the board
        if (!found) {
            for (int i = 0; i < BOARD_SIZE; i++) {
                for (int j = 0; j < BOARD_SIZE; j++) {
                    if (board[i][j] == number) {
                        board[i][j] = -1;
                        count++;
                        break;
                    }
                }
            }
        }

        // Print the board
        printBoard(board);

        // Check if the player has won
        if (checkWin(board)) {
            printf("You win!\n");
            break;
        }
    }

    // If the player has not won, print a message
    if (count == BOARD_SIZE * BOARD_SIZE) {
        printf("You lose!\n");
    }
}

// Main function
int main() {
    // Create the bingo board
    int board[BOARD_SIZE][BOARD_SIZE];
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = 0;
        }
    }

    // Play the game
    playGame(board);

    return 0;
}