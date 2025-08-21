//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_CARDS 52
#define HAND_SIZE 5
#define NUM_PLAYERS 2

typedef struct {
    char suit;
    char value;
} Card;

typedef struct {
    Card hand[HAND_SIZE];
    int score;
} Player;

// Function declarations
void shuffleDeck(Card *deck);
void dealCards(Card *deck, Player *players, int numPlayers);
void displayHand(Player player);
int evaluateHand(Player player);
void playGame();

// Main function
int main() {
    playGame();
    return 0;
}

void playGame() {
    Card deck[NUM_CARDS];
    Player players[NUM_PLAYERS];
    char suits[] = {'H', 'D', 'C', 'S'};
    char values[] = {'2', '3', '4', '5', '6', '7', '8', '9', 'T', 'J', 'Q', 'K', 'A'};

    // Initialize the deck
    int index = 0;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 13; j++) {
            deck[index++] = (Card){suits[i], values[j]};
        }
    }

    // Shuffle the deck
    shuffleDeck(deck);

    // Deal cards to the players
    dealCards(deck, players, NUM_PLAYERS);

    // Display players' hands and evaluate them
    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("Player %d's hand: ", i + 1);
        displayHand(players[i]);
        players[i].score = evaluateHand(players[i]);
        printf("Score: %d\n", players[i].score);
    }

    // Determine the winner
    if (players[0].score > players[1].score) {
        printf("Player 1 wins!\n");
    } else if (players[0].score < players[1].score) {
        printf("Player 2 wins!\n");
    } else {
        printf("It's a tie!\n");
    }
}

void shuffleDeck(Card *deck) {
    srand(time(NULL));
    for (int i = 0; i < NUM_CARDS; i++) {
        int j = rand() % NUM_CARDS;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void dealCards(Card *deck, Player *players, int numPlayers) {
    for (int i = 0; i < numPlayers; i++) {
        for (int j = 0; j < HAND_SIZE; j++) {
            players[i].hand[j] = deck[i * HAND_SIZE + j];
        }
    }
}

void displayHand(Player player) {
    for (int i = 0; i < HAND_SIZE; i++) {
        printf("%c%c ", player.hand[i].value, player.hand[i].suit);
    }
    printf("\n");
}

int evaluateHand(Player player) {
    int score = 0;
    int valuesCount[14] = {0}; // 2-10, J, Q, K, A

    for (int i = 0; i < HAND_SIZE; i++) {
        char value = player.hand[i].value;
        if (value >= '2' && value <= '9') {
            valuesCount[value - '2']++;
        } else if (value == 'T') {
            valuesCount[8]++;
        } else if (value == 'J') {
            valuesCount[9]++;
        } else if (value == 'Q') {
            valuesCount[10]++;
        } else if (value == 'K') {
            valuesCount[11]++;
        } else if (value == 'A') {
            valuesCount[12]++;
        }
    }

    // The scoring logic could be expanded here
    for (int i = 0; i < 14; i++) {
        if (valuesCount[i] > 1) {
            score += (i + 2) * valuesCount[i]; // Basic scoring by value
        }
    }

    return score;
}