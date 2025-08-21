//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARDS 8
#define NUM_ATTEMPTS 5

int main() {
    int i, j, k, num_matches = 0, attempts_left;
    int card_values[NUM_CARDS] = {1, 2, 3, 4, 5, 6, 7, 8};
    int card_positions[NUM_CARDS];
    int selected_cards[NUM_ATTEMPTS];
    int match_positions[NUM_ATTEMPTS];

    srand(time(NULL));

    for (i = 0; i < NUM_CARDS; i++) {
        card_positions[i] = i;
    }

    for (i = 0; i < NUM_ATTEMPTS; i++) {
        j = rand() % NUM_CARDS;
        k = rand() % NUM_CARDS;
        while (k == j) {
            k = rand() % NUM_CARDS;
        }
        selected_cards[i] = card_values[j];
        match_positions[i] = card_positions[k];
        card_positions[j] = card_positions[NUM_CARDS - 1];
        card_positions[k] = card_positions[NUM_CARDS - 1 - i];
    }

    printf("Welcome to the Memory Game!\n");
    printf("You will have %d attempts to match all the cards.\n", NUM_ATTEMPTS);
    printf("Press enter to begin...\n");
    getchar();

    for (i = 0; i < NUM_ATTEMPTS; i++) {
        printf("Attempt %d:\n", i + 1);
        for (j = 0; j < NUM_CARDS; j++) {
            if (selected_cards[i] == card_values[j]) {
                printf("%d ", card_values[j]);
            } else {
                printf("X ");
            }
        }
        printf("\n");

        attempts_left = NUM_ATTEMPTS - i - 1;
        printf("Attempts left: %d\n", attempts_left);

        if (i == NUM_ATTEMPTS - 1) {
            printf("Game over!\n");
            printf("You matched %d pairs.\n", num_matches);
        }
    }

    return 0;
}