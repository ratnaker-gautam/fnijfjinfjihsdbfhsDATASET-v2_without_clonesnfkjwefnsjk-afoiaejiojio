//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 25

int main() {
    int i, j, k, num, bingo_card[MAX_NUM][MAX_NUM], win_card[MAX_NUM][MAX_NUM], total_cards = 0, wins = 0;
    time_t t;

    // Seed the random number generator
    srand(time(NULL));

    // Create a bingo card
    for (i = 0; i < MAX_NUM; i++) {
        for (j = 0; j < MAX_NUM; j++) {
            bingo_card[i][j] = rand() % MAX_NUM + 1;
        }
    }

    // Print the bingo card
    for (i = 0; i < MAX_NUM; i++) {
        for (j = 0; j < MAX_NUM; j++) {
            printf("%d ", bingo_card[i][j]);
        }
        printf("\n");
    }

    // Draw numbers
    for (k = 0; wins < 1 && k < 100; k++) {
        num = rand() % MAX_NUM + 1;

        // Check if the number is on the bingo card
        for (i = 0; i < MAX_NUM; i++) {
            for (j = 0; j < MAX_NUM; j++) {
                if (bingo_card[i][j] == num) {
                    bingo_card[i][j] = 0;
                    win_card[i][j] = 1;
                }
            }
        }

        // Check if the player has won
        for (i = 0; i < MAX_NUM; i++) {
            if (win_card[i][0] == 5) {
                wins++;
            }
        }
    }

    // Print the winning card
    for (i = 0; i < MAX_NUM; i++) {
        for (j = 0; j < MAX_NUM; j++) {
            printf("%d ", win_card[i][j]);
        }
        printf("\n");
    }

    // Print the number of wins
    printf("Number of wins: %d\n", wins);

    return 0;
}