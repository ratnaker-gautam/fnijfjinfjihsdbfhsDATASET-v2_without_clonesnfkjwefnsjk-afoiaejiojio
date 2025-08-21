//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARDS 8
#define NUM_ROWS 4
#define NUM_COLS 2

typedef struct {
    int value;
    int matched;
} Card;

void initDeck(Card deck[]);
void printDeck(Card deck[]);
void shuffleDeck(Card deck[]);
void flipCard(Card *card);
int checkMatch(Card card1, Card card2);
void playGame(Card deck[]);

int main() {
    Card deck[NUM_CARDS];
    initDeck(deck);
    printf("Welcome to the Memory Game!\n");
    playGame(deck);
    return 0;
}

void initDeck(Card deck[]) {
    int i;
    for (i = 0; i < NUM_CARDS; i++) {
        deck[i].value = i + 1;
        deck[i].matched = 0;
    }
}

void printDeck(Card deck[]) {
    int i, j;
    for (i = 0; i < NUM_ROWS; i++) {
        for (j = 0; j < NUM_COLS; j++) {
            printf(" %d ", deck[(i * NUM_COLS) + j].value);
        }
        printf("\n");
    }
}

void shuffleDeck(Card deck[]) {
    int i, j, temp;
    srand(time(NULL));
    for (i = 0; i < NUM_CARDS; i++) {
        j = rand() % NUM_CARDS;
        temp = deck[i].value;
        deck[i].value = deck[j].value;
        deck[j].value = temp;
    }
}

void flipCard(Card *card) {
    card->matched =!card->matched;
}

int checkMatch(Card card1, Card card2) {
    return (card1.value == card2.value && card1.matched == card2.matched);
}

void playGame(Card deck[]) {
    int i, j, k, matches = 0;
    printf("Shuffling deck...\n");
    shuffleDeck(deck);
    printf("Deck shuffled.\n");
    printDeck(deck);
    for (i = 0; i < NUM_CARDS; i++) {
        for (j = 0; j < NUM_CARDS; j++) {
            if (i!= j && checkMatch(deck[i], deck[j])) {
                flipCard(&deck[i]);
                flipCard(&deck[j]);
                matches++;
            }
        }
    }
    printf("You found %d matches!\n", matches);
}