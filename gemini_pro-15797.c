//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5
#define BINGO_NUMBERS 75

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create a 5x5 bingo card
    int bingoCard[BINGO_SIZE][BINGO_SIZE];
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            bingoCard[i][j] = 0;
        }
    }

    // Fill the bingo card with random numbers
    int numbersLeft = BINGO_NUMBERS;
    while (numbersLeft > 0) {
        int randomNumber = rand() % BINGO_NUMBERS + 1;
        if (randomNumber != 0) {
            int found = 0;
            for (int i = 0; i < BINGO_SIZE; i++) {
                for (int j = 0; j < BINGO_SIZE; j++) {
                    if (bingoCard[i][j] == randomNumber) {
                        found = 1;
                        break;
                    }
                }
            }
            if (!found) {
                int row = rand() % BINGO_SIZE;
                int col = rand() % BINGO_SIZE;
                while (bingoCard[row][col] != 0) {
                    row = rand() % BINGO_SIZE;
                    col = rand() % BINGO_SIZE;
                }
                bingoCard[row][col] = randomNumber;
                numbersLeft--;
            }
        }
    }

    // Print the bingo card
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            printf("%2d ", bingoCard[i][j]);
        }
        printf("\n");
    }

    // Play the bingo game
    int calledNumbers[BINGO_NUMBERS];
    for (int i = 0; i < BINGO_NUMBERS; i++) {
        calledNumbers[i] = 0;
    }

    int winningRow = -1;
    int winningCol = -1;
    int winningDiag = -1;
    int winningNum = -1;

    while (winningRow == -1 || winningCol == -1 || winningDiag == -1) {
        // Call a random number
        int randomNumber = rand() % BINGO_NUMBERS + 1;

        // Check if the number has already been called
        if (calledNumbers[randomNumber] == 1) {
            continue;
        }

        // Mark the number as called
        calledNumbers[randomNumber] = 1;

        // Check for a winning row
        for (int i = 0; i < BINGO_SIZE; i++) {
            int rowWins = 1;
            for (int j = 0; j < BINGO_SIZE; j++) {
                if (bingoCard[i][j] != randomNumber) {
                    rowWins = 0;
                    break;
                }
            }
            if (rowWins) {
                winningRow = i;
                winningNum = randomNumber;
                break;
            }
        }

        // Check for a winning column
        for (int i = 0; i < BINGO_SIZE; i++) {
            int colWins = 1;
            for (int j = 0; j < BINGO_SIZE; j++) {
                if (bingoCard[j][i] != randomNumber) {
                    colWins = 0;
                    break;
                }
            }
            if (colWins) {
                winningCol = i;
                winningNum = randomNumber;
                break;
            }
        }

        // Check for a winning diagonal
        int diagWins1 = 1;
        for (int i = 0; i < BINGO_SIZE; i++) {
            if (bingoCard[i][i] != randomNumber) {
                diagWins1 = 0;
                break;
            }
        }
        int diagWins2 = 1;
        for (int i = 0; i < BINGO_SIZE; i++) {
            if (bingoCard[i][BINGO_SIZE - i - 1] != randomNumber) {
                diagWins2 = 0;
                break;
            }
        }
        if (diagWins1 || diagWins2) {
            winningDiag = randomNumber;
        }
    }

    // Print the winning message
    if (winningRow != -1) {
        printf("Bingo! Winning row: %d, Winning number: %d\n", winningRow + 1, winningNum);
    } else if (winningCol != -1) {
        printf("Bingo! Winning column: %d, Winning number: %d\n", winningCol + 1, winningNum);
    } else if (winningDiag != -1) {
        printf("Bingo! Winning diagonal: %d, Winning number: %d\n", winningDiag, winningNum);
    }

    return 0;
}