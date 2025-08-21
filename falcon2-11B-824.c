//Falcon2-11B DATASET v1.0 Category: Bingo Simulator ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BINGO_LINES 5
#define NUM_BINGO_NUMBERS 75

int main() {
    // Create an array of bingo numbers
    int bingoNumbers[NUM_BINGO_NUMBERS] = {0};

    // Initialize the bingo numbers
    srand(time(NULL));
    for (int i = 0; i < NUM_BINGO_NUMBERS; i++) {
        int randomNumber = rand() % 75;
        bingoNumbers[i] = randomNumber;
    }

    // Print the bingo numbers
    printf("Bingo Numbers: ");
    for (int i = 0; i < NUM_BINGO_NUMBERS; i++) {
        printf("%d ", bingoNumbers[i]);
    }
    printf("\n");

    // Create an array of bingo lines
    int bingoLines[NUM_BINGO_LINES][5] = {{0}, {0}, {0}, {0}, {0}};

    // Initialize the bingo lines
    for (int i = 0; i < NUM_BINGO_LINES; i++) {
        for (int j = 0; j < 5; j++) {
            bingoLines[i][j] = -1;
        }
    }

    // Check for a bingo
    int bingoFound = 0;
    for (int i = 0; i < NUM_BINGO_LINES; i++) {
        int lineCount = 0;
        for (int j = 0; j < 5; j++) {
            if (bingoLines[i][j]!= -1) {
                lineCount++;
            }
        }
        if (lineCount == 5) {
            printf("Bingo!\n");
            bingoFound = 1;
        }
    }

    // Print the bingo lines
    printf("Bingo Lines: ");
    for (int i = 0; i < NUM_BINGO_LINES; i++) {
        for (int j = 0; j < 5; j++) {
            printf("%d ", bingoLines[i][j]);
        }
        printf("\n");
    }

    return 0;
}