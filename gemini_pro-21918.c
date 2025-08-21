//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BINGO_SIZE 5
#define BINGO_NUMS 75

int main(int argc, char *argv[])
{
    // Linus Torvalds style? Sure, why not?
    // Let's make this program as efficient and concise as possible.

    // First, let's declare our variables.
    int i, j, k, l, m, n;
    int bingo_card[BINGO_SIZE][BINGO_SIZE];
    int bingo_nums[BINGO_NUMS];
    int bingo_drawn[BINGO_NUMS];

    // Now, let's initialize our variables.
    memset(bingo_card, 0, sizeof(bingo_card));
    memset(bingo_nums, 0, sizeof(bingo_nums));
    memset(bingo_drawn, 0, sizeof(bingo_drawn));

    // Time to generate our bingo card.
    for (i = 0; i < BINGO_SIZE; i++) {
        for (j = 0; j < BINGO_SIZE; j++) {
            do {
                bingo_card[i][j] = rand() % BINGO_NUMS + 1;
            } while (bingo_card[i][j] == 0);
        }
    }

    // Now, let's generate our bingo numbers.
    for (i = 0; i < BINGO_NUMS; i++) {
        do {
            bingo_nums[i] = rand() % BINGO_NUMS + 1;
        } while (bingo_nums[i] == 0);
    }

    // Time to play bingo!
    while (1) {
        // Draw a number.
        n = rand() % BINGO_NUMS;
        if (bingo_drawn[n]) {
            continue;
        }
        bingo_drawn[n] = 1;

        // Check for a winner.
        for (i = 0; i < BINGO_SIZE; i++) {
            for (j = 0; j < BINGO_SIZE; j++) {
                if (bingo_card[i][j] == n) {
                    bingo_card[i][j] = -1;
                    break;
                }
            }
        }

        // Check for a bingo.
        for (i = 0; i < BINGO_SIZE; i++) {
            for (j = 0; j < BINGO_SIZE; j++) {
                if (bingo_card[i][j] != -1) {
                    break;
                }
            }
            if (j == BINGO_SIZE) {
                printf("Bingo!\n");
                return 0;
            }
        }

        for (j = 0; j < BINGO_SIZE; j++) {
            for (i = 0; i < BINGO_SIZE; i++) {
                if (bingo_card[i][j] != -1) {
                    break;
                }
            }
            if (i == BINGO_SIZE) {
                printf("Bingo!\n");
                return 0;
            }
        }

        for (k = 0; k < BINGO_SIZE; k++) {
            for (l = 0; l < BINGO_SIZE; l++) {
                if (bingo_card[k][l] != -1) {
                    break;
                }
            }
            if (l == BINGO_SIZE) {
                printf("Bingo!\n");
                return 0;
            }
        }

        for (l = BINGO_SIZE - 1; l >= 0; l--) {
            for (k = 0; k < BINGO_SIZE; k++) {
                if (bingo_card[k][l] != -1) {
                    break;
                }
            }
            if (k == BINGO_SIZE) {
                printf("Bingo!\n");
                return 0;
            }
        }
    }

    return 0;
}