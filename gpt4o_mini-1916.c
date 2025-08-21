//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_CARDS 52
#define CARDS_IN_HAND 5
#define PLAYERS 2

typedef struct {
    int value; // 1-13 for Ace, 2-10, Jack=11, Queen=12, King=13
    char suit; // 'H', 'D', 'C', 'S' for Hearts, Diamonds, Clubs, Spades
} Card;

typedef struct {
    Card hand[CARDS_IN_HAND];
    int score; // Score to evaluate hand strength
} Player;

void shuffleDeck(Card *deck, int size) {
    srand(time(0));
    for (int i = 0; i < size; i++) {
        int j = rand() % size;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void initializeDeck(Card *deck) {
    char suits[] = {'H', 'D', 'C', 'S'};
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 13; j++) {
            deck[i * 13 + j].value = j + 1;
            deck[i * 13 + j].suit = suits[i];
        }
    }
}

void dealCards(Card *deck, Player *players) {
    for (int i = 0; i < PLAYERS; i++) {
        for (int j = 0; j < CARDS_IN_HAND; j++) {
            players[i].hand[j] = deck[i * CARDS_IN_HAND + j];
        }
    }
}

void printCard(Card card) {
    const char *values[] = {"", "A", "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K"};
    printf("%s%c ", values[card.value], card.suit);
}

void printPlayerHand(Player player, int playerIndex) {
    printf("Player %d's hand: ", playerIndex + 1);
    for (int i = 0; i < CARDS_IN_HAND; i++) {
        printCard(player.hand[i]);
    }
    printf("\n");
}

int calculateScore(Player *player) {
    // A simple scoring system, can be made complex as needed
    int score = 0;
    for (int i = 0; i < CARDS_IN_HAND; i++) {
        score += player->hand[i].value;
    }
    player->score = score;
    return score;
}

void declareWinner(Player *players) {
    if (players[0].score > players[1].score) {
        printf("Player 1 wins with a score of %d!\n", players[0].score);
    } else if (players[0].score < players[1].score) {
        printf("Player 2 wins with a score of %d!\n", players[1].score);
    } else {
        printf("It's a tie with both players scoring %d!\n", players[0].score);
    }
}

int main() {
    Card deck[MAX_CARDS];
    Player players[PLAYERS];

    // Initialize and shuffle deck
    initializeDeck(deck);
    shuffleDeck(deck, MAX_CARDS);

    // Deal cards to players
    dealCards(deck, players);

    // Show hands and calculate scores
    for (int i = 0; i < PLAYERS; i++) {
        printPlayerHand(players[i], i);
        calculateScore(&players[i]);
    }

    // Declare winner
    declareWinner(players);

    return 0;
}