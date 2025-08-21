//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define DECK_SIZE 52
#define HAND_SIZE 5
#define SUITS 4
#define RANKS 13
#define NUM_PLAYERS 2

typedef struct {
    char rank;
    char suit;
} Card;

typedef struct {
    Card hand[HAND_SIZE];
} Player;

const char ranks[RANKS] = {'2', '3', '4', '5', '6', '7', '8', '9', 'T', 'J', 'Q', 'K', 'A'};
const char suits[SUITS] = {'H', 'D', 'C', 'S'};

void shuffleDeck(Card *deck) {
    for (int i = 0; i < DECK_SIZE; i++) {
        int j = rand() % DECK_SIZE;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void createDeck(Card *deck) {
    int index = 0;
    for (int suit = 0; suit < SUITS; suit++) {
        for (int rank = 0; rank < RANKS; rank++) {
            deck[index].rank = ranks[rank];
            deck[index].suit = suits[suit];
            index++;
        }
    }
}

void dealCards(Card *deck, Player *players) {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = 0; j < HAND_SIZE; j++) {
            players[i].hand[j] = deck[i * HAND_SIZE + j];
        }
    }
}

void printCard(Card card) {
    printf("%c%c ", card.rank, card.suit); 
}

void printHand(Player player) {
    printf("Hand: ");
    for (int i = 0; i < HAND_SIZE; i++) {
        printCard(player.hand[i]);
    }
    printf("\n");
}

int compareHands(const Player *players) {
    // Simple comparison: Player 1 wins if they have a higher card (first comparison)
    int p1_highest = 0, p2_highest = 0;

    for (int i = 0; i < HAND_SIZE; i++) {
        if (players[0].hand[i].rank > players[0].hand[p1_highest].rank) {
            p1_highest = i;
        }
        if (players[1].hand[i].rank > players[1].hand[p2_highest].rank) {
            p2_highest = i;
        }
    }

    if (players[0].hand[p1_highest].rank > players[1].hand[p2_highest].rank) {
        return 1; // Player 1 wins
    } else if (players[0].hand[p1_highest].rank < players[1].hand[p2_highest].rank) {
        return 2; // Player 2 wins
    } else {
        return 0; // Tie
    }
}

int main() {
    srand(time(NULL));

    Card deck[DECK_SIZE];
    Player players[NUM_PLAYERS];

    createDeck(deck);
    shuffleDeck(deck);
    dealCards(deck, players);

    printf("Player 1 ");
    printHand(players[0]);
    printf("Player 2 ");
    printHand(players[1]);

    int result = compareHands(players);
    if (result == 1) {
        printf("Player 1 wins!\n");
    } else if (result == 2) {
        printf("Player 2 wins!\n");
    } else {
        printf("It's a tie!\n");
    }

    return 0;
}