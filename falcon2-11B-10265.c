//Falcon2-11B DATASET v1.0 Category: Poker Game ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct card {
    char suit;
    char value;
};

struct card deck[] = {
    {'S', 'A'}, {'S', '2'}, {'S', '3'}, {'S', '4'}, {'S', '5'}, {'S', '6'}, {'S', '7'}, {'S', '8'}, {'S', '9'},
    {'S', 'T'}, {'S', 'J'}, {'S', 'Q'}, {'S', 'K'},
    {'H', 'A'}, {'H', '2'}, {'H', '3'}, {'H', '4'}, {'H', '5'}, {'H', '6'}, {'H', '7'}, {'H', '8'}, {'H', '9'},
    {'H', 'T'}, {'H', 'J'}, {'H', 'Q'}, {'H', 'K'},
    {'D', 'A'}, {'D', '2'}, {'D', '3'}, {'D', '4'}, {'D', '5'}, {'D', '6'}, {'D', '7'}, {'D', '8'}, {'D', '9'},
    {'D', 'T'}, {'D', 'J'}, {'D', 'Q'}, {'D', 'K'},
    {'C', 'A'}, {'C', '2'}, {'C', '3'}, {'C', '4'}, {'C', '5'}, {'C', '6'}, {'C', '7'}, {'C', '8'}, {'C', '9'},
    {'C', 'T'}, {'C', 'J'}, {'C', 'Q'}, {'C', 'K'}
};

int main() {
    srand(time(NULL));
    int n = sizeof(deck) / sizeof(deck[0]);

    struct card cards[5];
    for (int i = 0; i < 5; i++) {
        int index = rand() % n;
        cards[i].suit = deck[index].suit;
        cards[i].value = deck[index].value;
    }

    // Print cards
    printf("Your cards are: ");
    for (int i = 0; i < 5; i++) {
        printf("%c%c\n", cards[i].suit, cards[i].value);
    }

    // Shuffle the deck
    int j = 0;
    for (int i = n - 1; i >= 0; i--) {
        int r = rand() % (i + 1);
        struct card temp = deck[i];
        deck[i] = deck[r];
        deck[r] = temp;
    }

    // Deal new cards
    for (int i = 0; i < 5; i++) {
        int index = rand() % n;
        cards[i].suit = deck[index].suit;
        cards[i].value = deck[index].value;
    }

    // Print new cards
    printf("Your new cards are: ");
    for (int i = 0; i < 5; i++) {
        printf("%c%c\n", cards[i].suit, cards[i].value);
    }

    return 0;
}