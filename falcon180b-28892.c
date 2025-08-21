//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARDS 20
#define MAX_TRIES 3

int deck[MAX_CARDS];
int card1, card2;
int tries = MAX_TRIES;
int matches = 0;
int wins = 0;

void init_deck() {
    for (int i = 0; i < MAX_CARDS; i++) {
        deck[i] = i;
    }
}

void shuffle_deck() {
    srand(time(0));
    for (int i = 0; i < MAX_CARDS; i++) {
        int j = rand() % MAX_CARDS;
        int temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void display_cards() {
    for (int i = 0; i < MAX_CARDS; i++) {
        printf("Card %d: %d\n", i+1, deck[i]);
    }
}

int play_game() {
    init_deck();
    shuffle_deck();
    display_cards();

    while (tries > 0 && matches < MAX_CARDS) {
        printf("Enter the number of the first card: ");
        scanf("%d", &card1);
        printf("Enter the number of the second card: ");
        scanf("%d", &card2);

        if (deck[card1] == deck[card2]) {
            printf("Match!\n");
            matches++;
        } else {
            printf("No match.\n");
        }

        display_cards();

        if (matches == MAX_CARDS) {
            printf("Congratulations! You won!\n");
            wins++;
            break;
        }

        tries--;
    }

    if (tries == 0) {
        printf("Game over. You lose.\n");
    } else {
        printf("Thanks for playing!\n");
    }

    return wins;
}

int main() {
    int result;

    while (1) {
        result = play_game();
        printf("Play again? (y/n): ");
        char choice;
        scanf(" %c", &choice);

        if (choice == 'n') {
            break;
        }
    }

    return 0;
}