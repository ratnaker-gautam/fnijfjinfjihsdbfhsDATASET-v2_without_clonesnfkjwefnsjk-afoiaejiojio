//Falcon2-11B DATASET v1.0 Category: Bingo Simulator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NUM_BINGO_CARDS 10
#define NUM_NUMBERS_PER_CARD 24

int main() {
    int num_cards[NUM_BINGO_CARDS];
    int num_numbers_per_card[NUM_BINGO_CARDS];
    int num_winners[NUM_BINGO_CARDS];

    // Generate random numbers for each card
    for (int i = 0; i < NUM_BINGO_CARDS; i++) {
        srand(time(NULL));
        num_cards[i] = rand() % NUM_BINGO_CARDS;
        num_numbers_per_card[i] = rand() % NUM_NUMBERS_PER_CARD;
    }

    // Simulate the game
    for (int round = 0; round < NUM_BINGO_CARDS; round++) {
        printf("Round %d:\n", round + 1);

        // Print the cards
        for (int i = 0; i < NUM_BINGO_CARDS; i++) {
            printf("Card %d:\n", i + 1);
            printf(" ");
            for (int j = 0; j < NUM_NUMBERS_PER_CARD; j++) {
                printf("%d ", num_cards[i] * NUM_NUMBERS_PER_CARD + j + 1);
            }
            printf("\n");
        }

        // Generate a random number for the round
        int num = rand() % (NUM_NUMBERS_PER_CARD * NUM_BINGO_CARDS);
        printf("Random number: %d\n", num);

        // Check if any card is a winner
        for (int i = 0; i < NUM_BINGO_CARDS; i++) {
            if (num_cards[i] * NUM_NUMBERS_PER_CARD + num <= num_numbers_per_card[i]) {
                num_winners[i] = 1;
                break;
            }
        }

        // Print the winners
        for (int i = 0; i < NUM_BINGO_CARDS; i++) {
            if (num_winners[i]) {
                printf("Winner: Card %d\n", i + 1);
            }
        }
    }

    return 0;
}