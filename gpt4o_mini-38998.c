//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARDS 52
#define NUM_PLAYERS 2
#define HAND_SIZE 5

typedef enum {
    SPADES = 0, HEARTS, DIAMONDS, CLUBS
} Suit;

typedef struct {
    int rank; // 2-14 (2-10, J=11, Q=12, K=13, A=14)
    Suit suit;
} Card;

typedef struct {
    Card hand[HAND_SIZE];
} Player;

Card deck[NUM_CARDS];
Player players[NUM_PLAYERS];

void initializeDeck() {
    int index = 0;
    for (int suit = SPADES; suit <= CLUBS; suit++) {
        for (int rank = 2; rank <= 14; rank++) {
            deck[index].rank = rank;
            deck[index].suit = suit;
            index++;
        }
    }
}

void shuffleDeck() {
    for (int i = 0; i < NUM_CARDS; i++) {
        int r = rand() % NUM_CARDS;
        Card temp = deck[i];
        deck[i] = deck[r];
        deck[r] = temp;
    }
}

void dealCards() {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = 0; j < HAND_SIZE; j++) {
            players[i].hand[j] = deck[i * HAND_SIZE + j];
        }
    }
}

void printCard(Card card) {
    char *suits[] = {"♠", "♥", "♦", "♣"};
    char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};
    printf("%s%s ", ranks[card.rank - 2], suits[card.suit]);
}

void printPlayerHand(int playerIndex) {
    printf("Player %d hand: ", playerIndex + 1);
    for (int i = 0; i < HAND_SIZE; i++) {
        printCard(players[playerIndex].hand[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    initializeDeck();
    shuffleDeck();
    dealCards();

    for (int i = 0; i < NUM_PLAYERS; i++) {
        printPlayerHand(i);
    }

    return 0;
}