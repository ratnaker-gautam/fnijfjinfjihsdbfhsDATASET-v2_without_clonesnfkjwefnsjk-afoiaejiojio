//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    // Define the bingo card size
    int rows = 5;
    int cols = 5;

    // Create the bingo card
    int card[rows][cols];

    // Initialize the random number generator
    srand(time(NULL));

    // Fill the bingo card with random numbers
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            card[i][j] = rand() % 99 + 1;
        }
    }

    // Print the bingo card
    printf("Bingo Card:\n");
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%2d ", card[i][j]);
        }
        printf("\n");
    }

    // Generate the bingo numbers
    int numbers[99];
    for (int i = 0; i < 99; i++) {
        numbers[i] = rand() % 99 + 1;
    }

    // Play the bingo game
    int gameOver = 0;
    int matches = 0;
    while (!gameOver) {
        // Draw a new bingo number
        int number = numbers[rand() % 99];

        // Check if the number is on the bingo card
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (card[i][j] == number) {
                    // Mark the number as matched
                    card[i][j] = -1;
                    matches++;

                    // Check if the player has won
                    if (matches >= rows * cols) {
                        gameOver = 1;
                        printf("You won!\n");
                    }
                }
            }
        }
    }

    return 0;
}