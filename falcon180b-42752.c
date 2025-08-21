//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARDS 8
#define NUM_ATTEMPTS 10

int main() {
    int cards[NUM_CARDS];
    int attempts;
    int matches = 0;
    int i, j, k, card1, card2;
    char play_again;

    srand(time(NULL));

    for (i = 0; i < NUM_CARDS; i++) {
        cards[i] = rand() % 4 + 1; // generate a random number between 1 and 4
    }

    printf("Welcome to the Memory Game!\n");
    printf("You have %d attempts to match all pairs.\n", NUM_ATTEMPTS);

    for (attempts = 0; attempts < NUM_ATTEMPTS; attempts++) {
        printf("Attempt %d:\n", attempts + 1);

        for (i = 0; i < NUM_CARDS; i++) {
            printf("%d ", cards[i]);
        }

        printf("\n");

        for (i = 0; i < NUM_CARDS - 1; i++) {
            for (j = i + 1; j < NUM_CARDS; j++) {
                if (cards[i] == cards[j]) {
                    printf("Match found at cards %d and %d!\n", i + 1, j + 1);
                    matches++;
                }
            }
        }

        if (matches == NUM_CARDS - 1) {
            printf("Congratulations, you have matched all pairs!\n");
            break;
        }
    }

    printf("\nDo you want to play again? (y/n): ");
    scanf(" %c", &play_again);

    if (play_again == 'y' || play_again == 'Y') {
        main();
    } else {
        printf("Thanks for playing!\n");
    }

    return 0;
}