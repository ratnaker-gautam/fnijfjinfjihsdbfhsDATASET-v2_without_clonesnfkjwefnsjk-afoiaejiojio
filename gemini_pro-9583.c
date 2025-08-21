//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 5
#define NUMBERS 75

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create the bingo board
    int board[SIZE][SIZE];
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = 0;
        }
    }

    // Generate random numbers for the bingo board
    int numbers[NUMBERS];
    for (int i = 0; i < NUMBERS; i++) {
        numbers[i] = i + 1;
    }

    for (int i = 0; i < NUMBERS; i++) {
        int r1 = rand() % NUMBERS;
        int r2 = rand() % NUMBERS;

        int temp = numbers[r1];
        numbers[r1] = numbers[r2];
        numbers[r2] = temp;
    }

    // Fill the bingo board with the random numbers
    int index = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = numbers[index];
            index++;
        }
    }

    // Print the bingo board
    printf("Bingo Board:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%2d ", board[i][j]);
        }
        printf("\n");
    }

    // Generate random numbers for the bingo game
    int calledNumbers[NUMBERS];
    for (int i = 0; i < NUMBERS; i++) {
        calledNumbers[i] = 0;
    }

    int number;
    while (1) {
        // Get a random number
        number = rand() % NUMBERS + 1;

        // Check if the number has already been called
        if (calledNumbers[number - 1] == 1) {
            continue;
        }

        // Mark the number as called
        calledNumbers[number - 1] = 1;

        // Print the called number
        printf("Called Number: %d\n", number);

        // Check for a winner
        int winner = 0;
        for (int i = 0; i < SIZE; i++) {
            // Check for a horizontal win
            int horizontalWin = 1;
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] != calledNumbers[j]) {
                    horizontalWin = 0;
                    break;
                }
            }
            if (horizontalWin) {
                winner = 1;
                break;
            }

            // Check for a vertical win
            int verticalWin = 1;
            for (int j = 0; j < SIZE; j++) {
                if (board[j][i] != calledNumbers[j]) {
                    verticalWin = 0;
                    break;
                }
            }
            if (verticalWin) {
                winner = 1;
                break;
            }

            // Check for a diagonal win
            int diagonalWin = 1;
            for (int j = 0; j < SIZE; j++) {
                if (board[j][j] != calledNumbers[j]) {
                    diagonalWin = 0;
                    break;
                }
            }
            if (diagonalWin) {
                winner = 1;
                break;
            }

            diagonalWin = 1;
            for (int j = 0; j < SIZE; j++) {
                if (board[j][SIZE - j - 1] != calledNumbers[j]) {
                    diagonalWin = 0;
                    break;
                }
            }
            if (diagonalWin) {
                winner = 1;
                break;
            }
        }

        // Check if there is a winner
        if (winner) {
            printf("We have a winner!\n");
            break;
        }
    }

    return 0;
}