//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_PLAYERS 4
#define CARDS_IN_HAND 5
#define DECK_SIZE 52

typedef struct {
    char name[20];
    int hand[CARDS_IN_HAND];
    int score;
} Player;

typedef struct {
    int deck[DECK_SIZE];
    int topCardIndex;
} Deck;

void initializeDeck(Deck *deck) {
    for (int i = 0; i < DECK_SIZE; i++) {
        deck->deck[i] = i; // Each card represented by an index
    }
    deck->topCardIndex = 0;
}

void shuffleDeck(Deck *deck) {
    for (int i = 0; i < DECK_SIZE; i++) {
        int j = rand() % DECK_SIZE;
        int temp = deck->deck[i];
        deck->deck[i] = deck->deck[j];
        deck->deck[j] = temp;
    }
}

void dealCards(Deck *deck, Player *players, int numPlayers) {
    for (int i = 0; i < numPlayers; i++) {
        for (int j = 0; j < CARDS_IN_HAND; j++) {
            players[i].hand[j] = deck->deck[deck->topCardIndex++];
        }
    }
}

void printHand(Player player) {
    printf("%s's hand: ", player.name);
    for (int i = 0; i < CARDS_IN_HAND; i++) {
        printf("%d ", player.hand[i]);
    }
    printf("\n");
}

int evaluateHand(Player player) {
    // Simple sum of cards for score (can be improved for actual poker scoring)
    int score = 0;
    for (int i = 0; i < CARDS_IN_HAND; i++) {
        score += player.hand[i];
    }
    player.score = score;
    return score;
}

void determineWinner(Player *players, int numPlayers) {
    int maxScore = -1;
    int winnerIndex = -1;
    for (int i = 0; i < numPlayers; i++) {
        if (players[i].score > maxScore) {
            maxScore = players[i].score;
            winnerIndex = i;
        }
    }
    printf("The winner is %s with a score of %d!\n", players[winnerIndex].name, players[winnerIndex].score);
}

int main() {
    srand(time(NULL));
    Deck deck;
    Player players[MAX_PLAYERS];
    int numPlayers = 4;

    initializeDeck(&deck);
    shuffleDeck(&deck);

    // Initialize players
    for (int i = 0; i < numPlayers; i++) {
        if (i == 0) {
            strcpy(players[i].name, "You");
        } else {
            sprintf(players[i].name, "Computer %d", i);
        }
    }

    dealCards(&deck, players, numPlayers);

    // Evaluate hands and print
    for (int i = 0; i < numPlayers; i++) {
        printHand(players[i]);
        evaluateHand(players[i]);
    }

    determineWinner(players, numPlayers);

    return 0;
}