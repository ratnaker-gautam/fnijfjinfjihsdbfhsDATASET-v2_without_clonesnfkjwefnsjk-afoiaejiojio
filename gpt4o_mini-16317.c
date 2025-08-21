//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARDS 52
#define NUM_PLAYERS 4
#define HAND_SIZE 5

const char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
const char *values[] = {
    "2", "3", "4", "5", "6", "7", "8", "9", "10", 
    "Jack", "Queen", "King", "Ace"
};

typedef struct {
    int value;
    int suit;
} Card;

typedef struct {
    Card hand[HAND_SIZE];
} Player;

void createDeck(Card deck[]) {
    for (int i = 0; i < NUM_CARDS; i++) {
        deck[i].value = i % 13;
        deck[i].suit = i / 13;
    }
}

void shuffleDeck(Card deck[]) {
    for (int i = 0; i < NUM_CARDS; i++) {
        int j = rand() % NUM_CARDS;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void dealCards(Card deck[], Player players[]) {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = 0; j < HAND_SIZE; j++) {
            players[i].hand[j] = deck[i * HAND_SIZE + j];
        }
    }
}

void printCard(Card card) {
    printf("%s of %s\n", values[card.value], suits[card.suit]);
}

void printPlayerHand(Player player) {
    for (int i = 0; i < HAND_SIZE; i++) {
        printCard(player.hand[i]);
    }
}

int compareCards(const void *a, const void *b) {
    return ((Card*)a)->value - ((Card*)b)->value;
}

void shapeShiftHand(Card hand[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = i + 1; j < size; j++) {
            if (hand[i].value == hand[j].value) {
                hand[i].value = (hand[i].value + 1) % 13; // Increment value
            }
        }
    }
}

void shapeShiftGame(Player players[]) {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        shapeShiftHand(players[i].hand, HAND_SIZE);
        qsort(players[i].hand, HAND_SIZE, sizeof(Card), compareCards);
    }
}

int main() {
    srand(time(0)); // Seed for randomness
    Card deck[NUM_CARDS];
    Player players[NUM_PLAYERS];

    createDeck(deck);
    shuffleDeck(deck);
    dealCards(deck, players);

    printf("Initial Hands:\n");
    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("Player %d:\n", i + 1);
        printPlayerHand(players[i]);
        printf("\n");
    }

    printf("Shapeshifted Hands:\n");
    shapeShiftGame(players);
    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("Player %d:\n", i + 1);
        printPlayerHand(players[i]);
        printf("\n");
    }

    return 0;
}