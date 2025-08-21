//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 5
#define NUM_BINGO 75

int main() {
    int bingo[NUM_BINGO];
    int bingo_card[ROWS][COLS];
    int i, j, k;
    char play_again;

    // Initialize bingo numbers
    for (i = 0; i < NUM_BINGO; i++) {
        bingo[i] = i + 1;
    }

    // Shuffle bingo numbers
    srand(time(NULL));
    for (i = 0; i < NUM_BINGO; i++) {
        j = rand() % NUM_BINGO;
        k = bingo[i];
        bingo[i] = bingo[j];
        bingo[j] = k;
    }

    // Initialize bingo card
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            bingo_card[i][j] = 0;
        }
    }

    // Print bingo card
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%3d ", bingo_card[i][j]);
        }
        printf("\n");
    }

    // Play bingo
    play_again = 'y';
    while (play_again == 'y') {
        int num_called = 0;
        while (num_called < NUM_BINGO) {
            i = rand() % NUM_BINGO;
            if (bingo_card[i / COLS][i % COLS] == 0) {
                bingo_card[i / COLS][i % COLS] = 1;
                printf("B%d\n", bingo[i]);
                num_called++;
            }
        }
        printf("\n");
        if (num_called == NUM_BINGO) {
            printf("Congratulations, you won!\n");
        } else {
            printf("Sorry, you didn't win this time.\n");
        }
        printf("Play again? (y/n) ");
        scanf(" %c", &play_again);
    }

    return 0;
}