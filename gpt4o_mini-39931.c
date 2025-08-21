//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARDS 5
#define NUM_PLAYERS 2
#define CARDS_IN_DECK 52

typedef enum { HEARTS, DIAMONDS, CLUBS, SPADES } Suit;
typedef struct {
    int value;  // 2-14(11=J, 12=Q, 13=K, 14=A)
    Suit suit;
} Card;

typedef struct {
    Card hand[NUM_CARDS];
    int score;
} Player;

Card deck[CARDS_IN_DECK];
int deckIndex = 0;

void initializeDeck() {
    int index = 0;
    for (int suit = 0; suit < 4; suit++) {
        for (int value = 2; value <= 14; value++) {
            deck[index].value = value;
            deck[index].suit = suit;
            index++;
        }
    }
    // Shuffle the deck
    srand(time(NULL));
    for (int i = 0; i < CARDS_IN_DECK; i++) {
        int r = rand() % CARDS_IN_DECK;
        Card temp = deck[i];
        deck[i] = deck[r];
        deck[r] = temp;
    }
    deckIndex = 0;
}

Card drawCard() {
    return deck[deckIndex++];
}

void evaluatePlayerScore(Player *player) {
    int highCard = 0;
    for (int i = 0; i < NUM_CARDS; i++) {
        if (player->hand[i].value > highCard) {
            highCard = player->hand[i].value;
        }
    }
    player->score = highCard; // Simplified: highest card wins
}

void printHand(Player *player) {
    for (int i = 0; i < NUM_CARDS; i++) {
        char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
        printf("Card %d: %d of %s\n", i + 1, player->hand[i].value, suits[player->hand[i].suit]);
    }
}

void playRound(Player *players, int currentPlayer) {
    if (currentPlayer >= NUM_PLAYERS) {
        for (int i = 0; i < NUM_PLAYERS; i++) {
            evaluatePlayerScore(&players[i]);
            printf("Player %d's hand:\n", i + 1);
            printHand(&players[i]);
        }
        int winner = (players[0].score > players[1].score) ? 0 : 1;
        printf("Player %d wins with score %d!\n", winner + 1, players[winner].score);
        return;
    }

    printf("Dealing cards to Player %d...\n", currentPlayer + 1);
    for (int i = 0; i < NUM_CARDS; i++) {
        players[currentPlayer].hand[i] = drawCard();
    }
    playRound(players, currentPlayer + 1);
}

int main() {
    Player players[NUM_PLAYERS];
    initializeDeck();
    playRound(players, 0);
    return 0;
}