//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define MAX_CARDS 20

// Card structure
typedef struct {
    int rank;
    int suit;
    int matched;
} Card;

// Function prototypes
void shuffleDeck(Card deck[]);
void printDeck(Card deck[]);
void flipCard(Card *card);
int matchCards(Card card1, Card card2);

int main() {
    Card deck[MAX_CARDS];
    int matches = 0;

    // Initialize deck
    for (int i = 0; i < MAX_CARDS; i++) {
        deck[i].rank = i + 1;
        deck[i].suit = i % 4 + 1;
        deck[i].matched = 0;
    }

    // Shuffle deck
    srand(time(NULL));
    for (int i = 0; i < MAX_CARDS; i++) {
        int j = rand() % MAX_CARDS;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }

    // Print deck
    printf("Deck shuffled:\n");
    printDeck(deck);

    // Play game
    while (matches < MAX_CARDS / 2) {
        int choice1, choice2;
        printf("\nEnter two card numbers to flip:\n");
        scanf("%d %d", &choice1, &choice2);
        flipCard(&deck[choice1 - 1]);
        flipCard(&deck[choice2 - 1]);
        if (matchCards(deck[choice1 - 1], deck[choice2 - 1])) {
            matches++;
            printf("\nCards matched!\n");
        } else {
            printf("\nCards did not match.\n");
        }
        printDeck(deck);
    }

    return 0;
}

// Shuffle deck
void shuffleDeck(Card deck[]) {
    for (int i = 0; i < MAX_CARDS; i++) {
        int j = rand() % MAX_CARDS;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

// Print deck
void printDeck(Card deck[]) {
    for (int i = 0; i < MAX_CARDS; i++) {
        printf("%d of %d\n", deck[i].rank, deck[i].suit);
    }
}

// Flip card
void flipCard(Card *card) {
    card->matched =!card->matched;
}

// Match cards
int matchCards(Card card1, Card card2) {
    if (card1.rank == card2.rank || card1.suit == card2.suit) {
        return 1;
    } else {
        return 0;
    }
}