//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_PLAYERS 4
#define CARDS_PER_HAND 5
#define DECK_SIZE 52

typedef struct {
    char *suit;
    char *rank;
} Card;

typedef struct {
    Card hand[CARDS_PER_HAND];
    int playerID;
} Player;

void initializeDeck(Card deck[]);
void shuffleDeck(Card deck[]);
void dealCards(Card deck[], Player players[], int numPlayers);
void printHand(Player player);
void printDeck(Card deck[]);
int compareHands(Player players[], int numPlayers);
void freeMemory(Card deck[]);

const char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
const char *ranks[] = {
    "2", "3", "4", "5", "6", "7", "8", "9", "10",
    "Jack", "Queen", "King", "Ace"
};

int main() {
    srand(time(NULL));
    
    Card deck[DECK_SIZE];
    Player players[MAX_PLAYERS];

    for (int i = 0; i < MAX_PLAYERS; i++) {
        players[i].playerID = i + 1;
    }

    initializeDeck(deck);
    shuffleDeck(deck);
    dealCards(deck, players, MAX_PLAYERS);

    for (int i = 0; i < MAX_PLAYERS; i++) {
        printf("Player %d's hand:\n", players[i].playerID);
        printHand(players[i]);
        printf("\n");
    }

    int winnerIndex = compareHands(players, MAX_PLAYERS);
    printf("Player %d wins!\n", players[winnerIndex].playerID);

    freeMemory(deck);

    return 0;
}

void initializeDeck(Card deck[]) {
    int index = 0;
    for (int suitIndex = 0; suitIndex < 4; suitIndex++) {
        for (int rankIndex = 0; rankIndex < 13; rankIndex++) {
            deck[index].suit = (char *)suits[suitIndex];
            deck[index].rank = (char *)ranks[rankIndex];
            index++;
        }
    }
}

void shuffleDeck(Card deck[]) {
    for (int i = 0; i < DECK_SIZE; i++) {
        int r = rand() % DECK_SIZE;
        Card temp = deck[i];
        deck[i] = deck[r];
        deck[r] = temp;
    }
}

void dealCards(Card deck[], Player players[], int numPlayers) {
    for (int i = 0; i < numPlayers; i++) {
        for (int j = 0; j < CARDS_PER_HAND; j++) {
            players[i].hand[j] = deck[i * CARDS_PER_HAND + j];
        }
    }
}

void printHand(Player player) {
    for (int i = 0; i < CARDS_PER_HAND; i++) {
        printf("%s of %s\n", player.hand[i].rank, player.hand[i].suit);
    }
}

int compareHands(Player players[], int numPlayers) {
    // Simulating hand evaluation by randomly selecting a winner for simplicity
    // In a real poker evaluation, this should implement actual poker rules
    return rand() % numPlayers;
}

void freeMemory(Card deck[]) {
    // In this case, memory is statically allocated and therefore does not require freeing
    // Placeholder for illustration if dynamic allocation were implemented.
}