//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLAYERS 4
#define CARDS_IN_HAND 5
#define DECK_SIZE 52

typedef struct {
    char suit;
    char rank;
} Card;

typedef struct {
    Card hand[CARDS_IN_HAND];
    int playerId;
} Player;

typedef struct {
    Card deck[DECK_SIZE];
    int topCardIndex;
} Deck;

void initializeDeck(Deck *deck) {
    char suits[] = {'H', 'D', 'C', 'S'};
    char ranks[] = {'2', '3', '4', '5', '6', '7', '8', '9', 'T', 'J', 'Q', 'K', 'A'};
    int index = 0;

    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 13; j++) {
            deck->deck[index].suit = suits[i];
            deck->deck[index].rank = ranks[j];
            index++;
        }
    }
    
    deck->topCardIndex = 0;
}

void shuffleDeck(Deck *deck) {
    for (int i = 0; i < DECK_SIZE; i++) {
        int j = rand() % DECK_SIZE;
        Card temp = deck->deck[i];
        deck->deck[i] = deck->deck[j];
        deck->deck[j] = temp;
    }
}

Card drawCard(Deck *deck) {
    return deck->deck[deck->topCardIndex++];
}

void initializePlayers(Player players[], int numberOfPlayers) {
    for (int i = 0; i < numberOfPlayers; i++) {
        players[i].playerId = i + 1;
        for (int j = 0; j < CARDS_IN_HAND; j++) {
            players[i].hand[j].suit = '\0';
            players[i].hand[j].rank = '\0';
        }
    }
}

void dealCards(Player players[], Deck *deck, int numberOfPlayers) {
    for (int i = 0; i < CARDS_IN_HAND; i++) {
        for (int j = 0; j < numberOfPlayers; j++) {
            players[j].hand[i] = drawCard(deck);
        }
    }
}

void printCard(const Card *card) {
    printf("%c%c ", card->rank, card->suit);
}

void printPlayerHand(const Player *player) {
    printf("Player %d's Hand: ", player->playerId);
    for (int i = 0; i < CARDS_IN_HAND; i++) {
        printCard(&player->hand[i]);
    }
    printf("\n");
}

void printGameState(Player players[], int numberOfPlayers) {
    for (int i = 0; i < numberOfPlayers; i++) {
        printPlayerHand(&players[i]);
    }
}

int main() {
    srand(time(NULL));

    Deck deck;
    initializeDeck(&deck);
    shuffleDeck(&deck);
    
    int numberOfPlayers = MAX_PLAYERS;
    Player players[MAX_PLAYERS];

    initializePlayers(players, numberOfPlayers);
    dealCards(players, &deck, numberOfPlayers);

    printGameState(players, numberOfPlayers);

    return 0;
}