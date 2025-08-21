//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: Cryptic
/*
 * Bingo Simulator
 *
 * Generates a random bingo card with numbers 1-90
 * and simulates a game of bingo
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARDS 10
#define MAX_NUMBERS 90

typedef struct {
    int card[MAX_NUMBERS];
    int numbers_called;
} card_t;

void generate_random_card(card_t *card) {
    int i;
    for (i = 0; i < MAX_NUMBERS; i++) {
        card->card[i] = rand() % MAX_NUMBERS + 1;
    }
}

void simulate_bingo(card_t *card) {
    int i, j, num_called;
    int called[MAX_NUMBERS];
    for (i = 0; i < MAX_NUMBERS; i++) {
        called[i] = 0;
    }
    for (i = 0; i < MAX_NUMBERS; i++) {
        num_called = rand() % MAX_NUMBERS + 1;
        for (j = 0; j < num_called; j++) {
            int num = rand() % MAX_NUMBERS + 1;
            while (called[num - 1]) {
                num = rand() % MAX_NUMBERS + 1;
            }
            called[num - 1] = 1;
            printf("%d ", num);
        }
        printf("\n");
    }
}

int main() {
    card_t cards[MAX_CARDS];
    int i;
    srand(time(NULL));
    for (i = 0; i < MAX_CARDS; i++) {
        generate_random_card(&cards[i]);
    }
    for (i = 0; i < MAX_CARDS; i++) {
        simulate_bingo(&cards[i]);
    }
    return 0;
}