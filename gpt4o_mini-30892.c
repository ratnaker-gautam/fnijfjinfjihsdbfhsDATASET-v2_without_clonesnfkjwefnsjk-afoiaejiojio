//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARDS 52
#define NUM_PLAYERS 2
#define CARDS_IN_HAND 5

typedef struct {
    char *suits[4];
    char *ranks[13];
} Deck;

typedef struct {
    int hand[CARDS_IN_HAND];
    char *name;
} Player;

void initializeDeck(Deck *deck) {
    deck->suits[0] = "Hearts";
    deck->suits[1] = "Diamonds";
    deck->suits[2] = "Clubs";
    deck->suits[3] = "Spades";

    deck->ranks[0] = "2";
    deck->ranks[1] = "3";
    deck->ranks[2] = "4";
    deck->ranks[3] = "5";
    deck->ranks[4] = "6";
    deck->ranks[5] = "7";
    deck->ranks[6] = "8";
    deck->ranks[7] = "9";
    deck->ranks[8] = "10";
    deck->ranks[9] = "Jack";
    deck->ranks[10] = "Queen";
    deck->ranks[11] = "King";
    deck->ranks[12] = "Ace";
}

void createDeck(int *deck) {
    for (int i = 0; i < NUM_CARDS; i++) {
        deck[i] = i;
    }
}

void shuffleDeck(int *deck) {
    for (int i = NUM_CARDS - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void dealCards(int *deck, Player *players) {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = 0; j < CARDS_IN_HAND; j++) {
            players[i].hand[j] = deck[i * CARDS_IN_HAND + j];
        }
    }
}

void printPlayerHand(Player *player, Deck *deck) {
    printf("%s's hand:\n", player->name);
    for (int i = 0; i < CARDS_IN_HAND; i++) {
        int card = player->hand[i];
        int rank = card % 13;
        int suit = card / 13;
        printf("  %s of %s\n", deck->ranks[rank], deck->suits[suit]);
    }
}

int main() {
    srand(time(0));

    Deck deck;
    Player players[NUM_PLAYERS];

    // Player initialization
    players[0].name = "Alice";
    players[1].name = "Bob";

    initializeDeck(&deck);

    int deckArray[NUM_CARDS];
    createDeck(deckArray);
    shuffleDeck(deckArray);
    dealCards(deckArray, players);

    for (int i = 0; i < NUM_PLAYERS; i++) {
        printPlayerHand(&players[i], &deck);
        printf("\n");
    }

    // Showdown: Simple rank counting (not a full poker game)
    // Score simplified - just counting high card value
    int highestCard = -1;
    int winner = -1;

    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = 0; j < CARDS_IN_HAND; j++) {
            int rank = players[i].hand[j] % 13;
            if (rank > highestCard) {
                highestCard = rank;
                winner = i;
            }
        }
    }

    printf("The winner is %s with the highest card!\n", players[winner].name);
    return 0;
}