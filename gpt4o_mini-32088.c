//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define DECK_SIZE 52
#define HAND_SIZE 5

const char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
const char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "Jack", "Queen", "King", "Ace"};

typedef struct {
    int rank;
    int suit;
} Card;

typedef struct {
    Card hand[HAND_SIZE];
} Player;

void initializeDeck(Card *deck) {
    for (int i = 0; i < DECK_SIZE; i++) {
        deck[i].rank = i % 13;
        deck[i].suit = i / 13;
    }
}

void shuffleDeck(Card *deck) {
    for (int i = 0; i < DECK_SIZE; i++) {
        int j = rand() % DECK_SIZE;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void dealHand(Card *deck, Player *player) {
    for (int i = 0; i < HAND_SIZE; i++) {
        player->hand[i] = deck[i];
    }
}

void printCard(Card card) {
    printf("%s of %s\n", ranks[card.rank], suits[card.suit]);
}

void printHand(Player player) {
    for (int i = 0; i < HAND_SIZE; i++) {
        printCard(player.hand[i]);
    }
}

int getCardValue(Card card) {
    return card.rank + 2; // Card values from 2 to 14
}

int evaluateHand(Player player) {
    int total = 0;
    for (int i = 0; i < HAND_SIZE; i++) {
        total += getCardValue(player.hand[i]);
    }
    return total;
}

int compareHands(Player player1, Player player2) {
    int value1 = evaluateHand(player1);
    int value2 = evaluateHand(player2);
    if (value1 > value2) {
        return 1;
    }
    if (value1 < value2) {
        return -1;
    }
    return 0;
}

int main() {
    srand(time(NULL));
    Card deck[DECK_SIZE];
    initializeDeck(deck);
    shuffleDeck(deck);

    Player player1, player2;
    dealHand(deck, &player1);
    dealHand(deck + HAND_SIZE, &player2);

    printf("Player 1's hand:\n");
    printHand(player1);
    printf("Total value: %d\n\n", evaluateHand(player1));

    printf("Player 2's hand:\n");
    printHand(player2);
    printf("Total value: %d\n\n", evaluateHand(player2));

    int comparison = compareHands(player1, player2);
    if (comparison > 0) {
        printf("Player 1 wins!\n");
    } else if (comparison < 0) {
        printf("Player 2 wins!\n");
    } else {
        printf("It's a tie!\n");
    }

    return 0;
}