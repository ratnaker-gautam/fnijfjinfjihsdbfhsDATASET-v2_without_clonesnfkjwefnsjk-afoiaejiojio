//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 5
#define TOTAL_NUMBERS 24

int main() {
    int bingoCards[ROWS][COLS];
    int numbers[TOTAL_NUMBERS];
    int i, j, k, n;
    char c;
    int playerWins = 0;

    // Initialize the bingo cards with random numbers
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            bingoCards[i][j] = rand() % 75 + 1;
        }
    }

    // Print the bingo cards
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", bingoCards[i][j]);
        }
        printf("\n");
    }

    // Shuffle and print the numbers
    srand(time(0));
    for (i = 0; i < TOTAL_NUMBERS; i++) {
        numbers[i] = rand() % 75 + 1;
    }
    for (i = 0; i < TOTAL_NUMBERS; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n");

    // Check for a win
    while (playerWins < TOTAL_NUMBERS) {
        for (i = 0; i < ROWS; i++) {
            for (j = 0; j < COLS; j++) {
                if (bingoCards[i][j] == numbers[playerWins]) {
                    printf("Bingo! Player %d wins!\n", playerWins + 1);
                    playerWins++;
                    break;
                }
            }
        }
        if (playerWins < TOTAL_NUMBERS) {
            printf("Next number: %d\n", numbers[playerWins]);
            playerWins++;
        }
    }

    return 0;
}