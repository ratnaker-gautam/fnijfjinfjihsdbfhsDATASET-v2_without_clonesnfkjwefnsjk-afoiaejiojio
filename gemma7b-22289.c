//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 25
#define MAX_ROUNDS 10

int main() {
    int rounds = 0, current_num = 0, bingo_card[MAX_NUM][MAX_NUM] = {{0}}, winning_card[MAX_NUM][MAX_NUM] = {{0}};
    char is_won = 0, card_filled = 0, winner_announced = 0;
    time_t t;

    // Seed the random number generator
    srand(time(NULL));

    // Generate the bingo card
    for (int r = 0; r < MAX_NUM; r++) {
        for (int c = 0; c < MAX_NUM; c++) {
            bingo_card[r][c] = rand() % MAX_NUM + 1;
        }
    }

    // Simulate the rounds
    while (!winner_announced && rounds < MAX_ROUNDS) {
        // Draw the current number
        current_num = rand() % MAX_NUM + 1;

        // Check if the current number is on the winning card
        for (int r = 0; r < MAX_NUM; r++) {
            for (int c = 0; c < MAX_NUM; c++) {
                if (bingo_card[r][c] == current_num) {
                    winning_card[r][c] = 1;
                }
            }
        }

        // Check if the winning card is complete
        for (int r = 0; r < MAX_NUM; r++) {
            for (int c = 0; c < MAX_NUM; c++) {
                if (winning_card[r][c] == 0) {
                    card_filled = 0;
                } else {
                    card_filled = 1;
                }
            }

            if (card_filled) {
                is_won = 1;
                winner_announced = 1;
            }
        }

        rounds++;
    }

    // Announce the winner
    if (is_won) {
        printf("Congratulations! The winner is:");
        for (int r = 0; r < MAX_NUM; r++) {
            for (int c = 0; c < MAX_NUM; c++) {
                if (winning_card[r][c] == 1) {
                    printf(" %d ", bingo_card[r][c]);
                }
            }
        }
    } else {
        printf("No winner!");
    }

    return 0;
}