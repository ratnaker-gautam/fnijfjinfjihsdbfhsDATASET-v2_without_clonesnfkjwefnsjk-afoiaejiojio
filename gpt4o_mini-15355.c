//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DECK_SIZE 52
#define HAND_SIZE 5
#define PLAYER_COUNT 2

const char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
const char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};

typedef struct {
    int rank;
    int suit;
} Card;

typedef struct {
    Card hand[HAND_SIZE];
    int score;
} Player;

void shuffleDeck(Card *deck) {
    for (int i = 0; i < DECK_SIZE; i++) {
        int j = rand() % DECK_SIZE;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void createDeck(Card *deck) {
    for (int i = 0; i < DECK_SIZE; i++) {
        deck[i].rank = i % 13;
        deck[i].suit = i / 13;
    }
}

void dealHands(Card *deck, Player *players) {
    for (int i = 0; i < PLAYER_COUNT; i++) {
        for (int j = 0; j < HAND_SIZE; j++) {
            players[i].hand[j] = deck[i * HAND_SIZE + j];
        }
    }
}

void printCard(Card card) {
    printf("%s of %s\n", ranks[card.rank], suits[card.suit]);
}

void printHand(Player player) {
    printf("Hand:\n");
    for (int i = 0; i < HAND_SIZE; i++) {
        printCard(player.hand[i]);
    }
}

int evaluateHand(Player player) {
    int counts[13] = {0};
    for (int i = 0; i < HAND_SIZE; i++) {
        counts[player.hand[i].rank]++;
    }
    
    int pairs = 0;
    int threeOfAKind = 0;
    int fourOfAKind = 0;

    for (int i = 0; i < 13; i++) {
        if (counts[i] == 2) pairs++;
        if (counts[i] == 3) threeOfAKind++;
        if (counts[i] == 4) fourOfAKind++;
    }

    if (fourOfAKind > 0) return 7; // Four of a kind
    if (threeOfAKind > 0 && pairs > 0) return 6; // Full house
    if (threeOfAKind > 0) return 3; // Three of a kind
    if (pairs > 1) return 2; // Two pair
    if (pairs > 0) return 1; // One pair
    return 0; // High card
}

void determineWinner(Player *players) {
    int highestScore = -1;
    int winnerIndex = -1;

    for (int i = 0; i < PLAYER_COUNT; i++) {
        players[i].score = evaluateHand(players[i]);
        if (players[i].score > highestScore) {
            highestScore = players[i].score;
            winnerIndex = i;
        }
    }

    printf("\nThe winner is Player %d with a score of %d!\n", winnerIndex + 1, highestScore);
}

int main() {
    srand(time(NULL));
    Card deck[DECK_SIZE];
    Player players[PLAYER_COUNT];

    createDeck(deck);
    shuffleDeck(deck);
    dealHands(deck, players);

    for (int i = 0; i < PLAYER_COUNT; i++) {
        printf("\nPlayer %d:\n", i + 1);
        printHand(players[i]);
    }

    determineWinner(players);
    return 0;
}