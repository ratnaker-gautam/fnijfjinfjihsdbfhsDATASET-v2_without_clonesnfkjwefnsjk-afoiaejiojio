//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Structure to represent a card
typedef struct card {
    int rank;
    int suit;
} card;

// Function to compare two cards
int compare_cards(const void *a, const void *b) {
    const card *card1 = (const card *)a;
    const card *card2 = (const card *)b;

    // Compare the ranks of the cards
    if (card1->rank < card2->rank) {
        return -1;
    } else if (card1->rank > card2->rank) {
        return 1;
    } else {
        // If the ranks are equal, compare the suits
        return card1->suit - card2->suit;
    }
}

// Function to print a card
void print_card(const card *card) {
    const char *ranks[] = {"Ace", "Two", "Three", "Four", "Five", "Six", "Seven", "Eight", "Nine", "Ten", "Jack", "Queen", "King"};
    const char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};

    printf("%s of %s\n", ranks[card->rank], suits[card->suit]);
}

// Function to shuffle a deck of cards
void shuffle_deck(card *deck, int size) {
    for (int i = 0; i < size; i++) {
        // Generate a random index
        int j = rand() % size;

        // Swap the cards at indices i and j
        card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create a deck of cards
    card deck[52];
    for (int i = 0; i < 52; i++) {
        deck[i].rank = i % 13;
        deck[i].suit = i / 13;
    }

    // Shuffle the deck
    shuffle_deck(deck, 52);

    // Sort the deck
    qsort(deck, 52, sizeof(card), compare_cards);

    // Print the sorted deck
    for (int i = 0; i < 52; i++) {
        print_card(&deck[i]);
    }

    return 0;
}