//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function prototypes
void generateDeck(char deck[]);
void printDeck(char deck[]);
int matchCards(char deck[], int numCards);

int main() {
    srand(time(NULL));
    char deck[26];
    int numCards = 0;

    generateDeck(deck);
    printf("Press enter to start the game.\n");
    getchar();

    while (numCards < 26) {
        int match = matchCards(deck, numCards);

        if (match == 1) {
            printf("You found a match!\n");
            numCards++;
        } else if (match == -1) {
            printf("You flipped the cards back over.\n");
        }
    }

    printf("Congratulations! You won the game!\n");
    return 0;
}

// Generates a deck of cards with 26 cards (A-Z)
void generateDeck(char deck[]) {
    for (int i = 0; i < 26; i++) {
        deck[i] = 'A' + i;
    }
}

// Prints the current state of the deck
void printDeck(char deck[]) {
    for (int i = 0; i < 26; i++) {
        if (deck[i] == 'A' + i) {
            printf("%c ", deck[i]);
        } else {
            printf("_ ");
        }
    }
}

// Checks if two cards match and flips them over if they do
int matchCards(char deck[], int numCards) {
    int card1, card2;
    char flippedCard1, flippedCard2;

    // Find two cards that haven't been flipped yet
    do {
        card1 = rand() % 26;
        card2 = rand() % 26;
    } while (deck[card1]!= 'A' + card1 || deck[card2]!= 'A' + card2);

    // Flip the cards over
    flippedCard1 = deck[card1];
    deck[card1] = 'A' + card1;

    flippedCard2 = deck[card2];
    deck[card2] = 'A' + card2;

    if (flippedCard1 == flippedCard2) {
        return 1;
    } else {
        return -1;
    }
}