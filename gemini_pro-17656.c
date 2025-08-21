//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Define the bingo card
    int bingoCard[5][5];

    // Fill the bingo card with random numbers
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            bingoCard[i][j] = rand() % 90 + 1;
        }
    }

    // Print the bingo card
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            printf("%d ", bingoCard[i][j]);
        }
        printf("\n");
    }

    // Define the bingo numbers
    int bingoNumbers[90];

    // Fill the bingo numbers array with the numbers from 1 to 90
    for (int i = 0; i < 90; i++) {
        bingoNumbers[i] = i + 1;
    }

    // Shuffle the bingo numbers
    for (int i = 0; i < 90; i++) {
        int j = rand() % 90;
        int temp = bingoNumbers[i];
        bingoNumbers[i] = bingoNumbers[j];
        bingoNumbers[j] = temp;
    }

    // Play the bingo game
    int bingoCalled = 0;
    int bingoWinners = 0;
    int bingoMatches[5][5];

    for (int i = 0; i < 90; i++) {
        // Get the next bingo number
        int bingoNumber = bingoNumbers[i];

        // Check if the bingo number is on the bingo card
        for (int j = 0; j < 5; j++) {
            for (int k = 0; k < 5; k++) {
                if (bingoCard[j][k] == bingoNumber) {
                    // Mark the bingo number as called
                    bingoCalled++;

                    // Store the bingo number in the matches array
                    bingoMatches[j][k] = bingoNumber;

                    // Check if the player has won bingo
                    if (checkBingo(bingoMatches)) {
                        bingoWinners++;
                    }
                }
            }
        }

        // Print the bingo number
        printf("%d ", bingoNumber);

        // Check if there are any bingo winners
        if (bingoWinners > 0) {
            printf("\nBingo! Winners: %d\n", bingoWinners);
            break;
        }
    }

    return 0;
}

int checkBingo(int bingoMatches[5][5]) {
    // Check for horizontal bingos
    for (int i = 0; i < 5; i++) {
        int bingoCount = 0;
        for (int j = 0; j < 5; j++) {
            if (bingoMatches[i][j] != 0) {
                bingoCount++;
            }
        }
        if (bingoCount == 5) {
            return 1;
        }
    }

    // Check for vertical bingos
    for (int i = 0; i < 5; i++) {
        int bingoCount = 0;
        for (int j = 0; j < 5; j++) {
            if (bingoMatches[j][i] != 0) {
                bingoCount++;
            }
        }
        if (bingoCount == 5) {
            return 1;
        }
    }

    // Check for diagonal bingos
    int bingoCount1 = 0;
    for (int i = 0; i < 5; i++) {
        if (bingoMatches[i][i] != 0) {
            bingoCount1++;
        }
    }
    if (bingoCount1 == 5) {
        return 1;
    }

    int bingoCount2 = 0;
    for (int i = 0; i < 5; i++) {
        if (bingoMatches[i][4 - i] != 0) {
            bingoCount2++;
        }
    }
    if (bingoCount2 == 5) {
        return 1;
    }

    // No bingo
    return 0;
}