//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARDS 52
#define NUM_PLAYERS 2
#define CARDS_IN_HAND 5

typedef enum { CLUBS, DIAMONDS, HEARTS, SPADES } Suit;
typedef enum { TWO = 2, THREE, FOUR, FIVE, SIX, SEVEN, EIGHT, NINE, TEN, JACK, QUEEN, KING, ACE } Rank;

typedef struct {
    Suit suit;
    Rank rank;
} Card;

typedef struct {
    Card hand[CARDS_IN_HAND];
    int score;
} Player;

void initializeDeck(Card *deck);
void shuffleDeck(Card *deck);
void dealCards(Card *deck, Player *players);
void printHand(Player player);
int calculateScore(Player player);
void determineWinner(Player players[]);
void playGame();

int main() {
    srand(time(NULL));
    playGame();
    return 0;
}

void playGame() {
    Card deck[NUM_CARDS];
    Player players[NUM_PLAYERS];

    initializeDeck(deck);
    shuffleDeck(deck);
    dealCards(deck, players);
    
    for (int i = 0; i < NUM_PLAYERS; i++) {
        players[i].score = calculateScore(players[i]);
        printf("Player %d's Hand: ", i + 1);
        printHand(players[i]);
        printf("Score: %d\n", players[i].score);
    }

    determineWinner(players);
}

void initializeDeck(Card *deck) {
    int index = 0;
    for (int suit = CLUBS; suit <= SPADES; suit++) {
        for (int rank = TWO; rank <= ACE; rank++) {
            deck[index].suit = suit;
            deck[index].rank = rank;
            index++;
        }
    }
}

void shuffleDeck(Card *deck) {
    for (int i = 0; i < NUM_CARDS; i++) {
        int r = rand() % NUM_CARDS;
        Card temp = deck[i];
        deck[i] = deck[r];
        deck[r] = temp;
    }
}

void dealCards(Card *deck, Player *players) {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = 0; j < CARDS_IN_HAND; j++) {
            players[i].hand[j] = deck[i * CARDS_IN_HAND + j];
        }
    }
}

void printHand(Player player) {
    for (int i = 0; i < CARDS_IN_HAND; i++) {
        printf("%d of %d ", player.hand[i].rank, player.hand[i].suit);
    }
    printf("\n");
}

int calculateScore(Player player) {
    int score = 0;
    for (int i = 0; i < CARDS_IN_HAND; i++) {
        score += player.hand[i].rank;
    }
    return score;
}

void determineWinner(Player players[]) {
    if (players[0].score > players[1].score) {
        printf("Player 1 wins!\n");
    } else if (players[0].score < players[1].score) {
        printf("Player 2 wins!\n");
    } else {
        printf("It's a tie!\n");
    }
}