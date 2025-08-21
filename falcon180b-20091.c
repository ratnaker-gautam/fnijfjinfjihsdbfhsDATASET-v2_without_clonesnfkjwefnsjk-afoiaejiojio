//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 4
#define COLS 4
#define TOTAL_CARDS 8
#define NUM_CARDS_PER_ROW 2

int main() {
    int i, j, k, card1, card2, matches = 0;
    int cards[TOTAL_CARDS];
    char card_images[] = {'H', 'S', 'D', 'C'};
    char card_suits[] = {'H', 'S', 'D', 'C'};

    srand(time(NULL));
    for (i = 0; i < TOTAL_CARDS; i++) {
        cards[i] = i + 1;
    }

    for (i = 0; i < TOTAL_CARDS; i++) {
        k = rand() % TOTAL_CARDS;
        card1 = cards[i];
        cards[i] = cards[k];
        cards[k] = card1;
    }

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if ((i * COLS + j) < TOTAL_CARDS) {
                printf("Card %d: %c%c\n", cards[(i * COLS) + j] + 1, card_images[cards[(i * COLS) + j] % 4], card_suits[cards[(i * COLS) + j] % 4]);
            }
        }
    }

    for (i = 0; i < TOTAL_CARDS / 2; i++) {
        card1 = cards[i * 2];
        card2 = cards[i * 2 + 1];
        if (card1 == card2) {
            matches++;
        } else {
            printf("Card %d: %c%c\n", card1 + 1, card_images[card1 % 4], card_suits[card1 % 4]);
            printf("Card %d: %c%c\n", card2 + 1, card_images[card2 % 4], card_suits[card2 % 4]);
        }
    }

    printf("Matches: %d\n", matches);

    return 0;
}