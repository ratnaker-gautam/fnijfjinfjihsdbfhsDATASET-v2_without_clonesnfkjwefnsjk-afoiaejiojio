//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NUM_CARDS 52
#define NUM_PLAYERS 2
#define CARDS_PER_HAND 5

typedef struct {
    char* suit;
    char* value;
} Card;

typedef struct {
    Card hand[CARDS_PER_HAND];
    char* name;
} Player;

const char* suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
const char* values[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "Jack", "Queen", "King", "Ace"};

void createDeck(Card* deck) {
    for(int i = 0; i < NUM_CARDS; i++) {
        deck[i].suit = (char*)suits[i / 13];
        deck[i].value = (char*)values[i % 13];
    }
}

void shuffleDeck(Card* deck) {
    srand(time(NULL));
    for(int i = 0; i < NUM_CARDS; i++) {
        int randIndex = rand() % NUM_CARDS;
        Card temp = deck[i];
        deck[i] = deck[randIndex];
        deck[randIndex] = temp;
    }
}

void dealCards(Card* deck, Player* player) {
    for(int i = 0; i < CARDS_PER_HAND; i++) {
        player->hand[i] = deck[i * NUM_PLAYERS];
    }
}

void printHand(Player* player) {
    printf("Player: %s's Hand:\n", player->name);
    for(int i = 0; i < CARDS_PER_HAND; i++) {
        printf("  %s of %s\n", player->hand[i].value, player->hand[i].suit);
    }
}

void declareWinner(Player* player1, Player* player2) {
    // Simple winner declaration based on highest card (for demo purposes)
    // In a real game, you'd want to evaluate hands as per poker rules.
    
    // Here we will just showcase player names since we have no proper evaluation
    printf("Alas! The duel is over.\n");
    printf("The esteemed %s has claimed victory over %s!\n", player1->name, player2->name);
}

int main() {
    Card deck[NUM_CARDS];
    createDeck(deck);
    shuffleDeck(deck);

    Player players[NUM_PLAYERS];
    players[0].name = "Sir Lancelot";
    players[1].name = "Lady Guinevere";

    dealCards(deck, &players[0]);
    dealCards(deck + 1, &players[1]); // Deal next set of cards to second player

    printHand(&players[0]);
    printHand(&players[1]);

    declareWinner(&players[0], &players[1]);

    return 0;
}