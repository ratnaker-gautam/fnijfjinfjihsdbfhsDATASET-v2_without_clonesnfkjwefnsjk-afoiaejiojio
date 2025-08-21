//Falcon2-11B DATASET v1.0 Category: Memory Game ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NUM_CARDS 52
#define NUM_ROWS 4
#define NUM_COLS 13

typedef struct {
    int value;
    char suit;
} Card;

typedef struct {
    Card cards[NUM_CARDS];
    int row;
    int col;
} Deck;

typedef struct {
    int index1;
    int index2;
} Match;

int main() {
    Deck deck;
    int num_matches = 0;

    for (int i = 0; i < NUM_CARDS; i++) {
        deck.cards[i].value = i + 1;
        deck.cards[i].suit = 'S';
    }

    // Shuffle the deck
    srand(time(NULL));
    for (int i = 0; i < NUM_CARDS - 1; i++) {
        int j = rand() % NUM_CARDS;
        Card temp = deck.cards[i];
        deck.cards[i] = deck.cards[j];
        deck.cards[j] = temp;
    }

    printf("The deck is shuffled.\n");

    // Deal the deck
    for (int i = 0; i < NUM_ROWS * NUM_COLS; i++) {
        for (int j = 0; j < NUM_CARDS; j++) {
            if (deck.cards[j].value == 1) {
                deck.cards[j].value = 0;
                break;
            } else {
                deck.cards[j].value = 1;
            }
        }

        int row = rand() % NUM_ROWS;
        int col = rand() % NUM_COLS;

        printf("Dealing card %d to row %d, col %d.\n", deck.cards[0].value, row, col);
        deck.row = row;
        deck.col = col;
        deck.cards[0].value = 0;
    }

    printf("The deck is dealt.\n");

    // Print the deck
    printf("Deck:\n");
    for (int i = 0; i < NUM_ROWS; i++) {
        printf("Row %d:\n", i);
        for (int j = 0; j < NUM_COLS; j++) {
            printf(" %d ", deck.cards[i * NUM_COLS + j].value);
        }
        printf("\n");
    }

    printf("---------------------\n");

    int matches = 0;
    for (int i = 0; i < NUM_ROWS * NUM_COLS; i++) {
        if (deck.cards[i].value == 1) {
            printf("Match!\n");
            num_matches++;
        }
    }

    printf("You found %d matches.\n", num_matches);

    return 0;
}