//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 5
#define TOTAL_CELLS (ROWS * COLS)
#define NUM_BINGO_CHIPS 75

int main() {
    int bingoCards[TOTAL_CELLS];
    int numChipsPerCard = TOTAL_CELLS / NUM_BINGO_CHIPS;
    int i, j, k, numChipsLeft = TOTAL_CELLS;
    char bingoCard[ROWS][COLS];

    srand(time(NULL));

    // Initialize the bingo cards with random numbers
    for (i = 0; i < TOTAL_CELLS; i++) {
        bingoCards[i] = rand() % 15 + 1;
    }

    // Print the bingo cards
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if ((i == 0 && j == 0) || (i == ROWS - 1 && j == COLS - 1)) {
                sprintf(bingoCard[i][j], "%d", bingoCards[k]);
            } else {
                sprintf(bingoCard[i][j], " ");
            }
        }
    }

    // Print the bingo cards
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%s ", bingoCard[i][j]);
        }
        printf("\n");
    }

    // Call out the numbers
    for (i = 0; i < NUM_BINGO_CHIPS; i++) {
        int num = rand() % 15 + 1;
        while (numChipsLeft > 0 && num == bingoCards[k]) {
            num = rand() % 15 + 1;
        }
        printf("B%d\n", num);
    }

    return 0;
}