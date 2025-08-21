//Falcon2-11B DATASET v1.0 Category: Bingo Simulator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARDS 10
#define NUM_ROWS 5
#define NUM_COLS 5

typedef struct {
    int card[NUM_ROWS][NUM_COLS];
    int winning_card;
} card_t;

int main() {
    srand(time(NULL));
    card_t cards[NUM_CARDS];

    // Generate random bingo cards
    for (int i = 0; i < NUM_CARDS; i++) {
        for (int j = 0; j < NUM_ROWS; j++) {
            for (int k = 0; k < NUM_COLS; k++) {
                cards[i].card[j][k] = rand() % (NUM_ROWS * NUM_COLS) + 1;
            }
        }
    }

    // Print bingo cards
    for (int i = 0; i < NUM_CARDS; i++) {
        for (int j = 0; j < NUM_ROWS; j++) {
            for (int k = 0; k < NUM_COLS; k++) {
                printf("%d ", cards[i].card[j][k]);
            }
            printf("\n");
        }
    }

    // Check for winning bingo card
    for (int i = 0; i < NUM_CARDS; i++) {
        int row_sum[NUM_ROWS], col_sum[NUM_COLS];
        for (int j = 0; j < NUM_ROWS; j++) {
            row_sum[j] = 0;
        }
        for (int j = 0; j < NUM_COLS; j++) {
            col_sum[j] = 0;
        }

        for (int j = 0; j < NUM_ROWS; j++) {
            for (int k = 0; k < NUM_COLS; k++) {
                row_sum[j] += cards[i].card[j][k];
                col_sum[k] += cards[i].card[j][k];
            }
        }

        for (int j = 0; j < NUM_ROWS; j++) {
            for (int k = 0; k < NUM_COLS; k++) {
                if (cards[i].card[j][k] == row_sum[j] || cards[i].card[j][k] == col_sum[k]) {
                    printf("Bingo!\n");
                    cards[i].winning_card = cards[i].card[j][k];
                }
            }
        }
    }

    // Print winning bingo card
    for (int i = 0; i < NUM_CARDS; i++) {
        if (cards[i].winning_card!= -1) {
            printf("Card %d has a winning bingo with number %d.\n", i + 1, cards[i].winning_card);
        }
    }

    return 0;
}