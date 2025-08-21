//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DECK_SIZE 52
#define HAND_SIZE 5

typedef struct {
    char *rank;
    char *suit;
} Card;

void initializeDeck(Card *deck) {
    const char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};
    const char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
    
    int index = 0;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 13; j++) {
            deck[index].rank = (char *)ranks[j];
            deck[index].suit = (char *)suits[i];
            index++;
        }
    }
}

void shuffleDeck(Card *deck) {
    for (int i = 0; i < DECK_SIZE; i++) {
        int randIndex = rand() % DECK_SIZE;
        Card temp = deck[i];
        deck[i] = deck[randIndex];
        deck[randIndex] = temp;
    }
}

void dealHand(Card *deck, Card *hand) {
    for (int i = 0; i < HAND_SIZE; i++) {
        hand[i] = deck[i];
    }
}

void printHand(Card *hand) {
    printf("Your hand:\n");
    for (int i = 0; i < HAND_SIZE; i++) {
        printf("%s of %s\n", hand[i].rank, hand[i].suit);
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    Card deck[DECK_SIZE];
    Card playerHand[HAND_SIZE];

    initializeDeck(deck);
    shuffleDeck(deck);
    dealHand(deck, playerHand);
    printHand(playerHand);
    
    printf("Good luck at the Poker table!\n");
    return 0;
}