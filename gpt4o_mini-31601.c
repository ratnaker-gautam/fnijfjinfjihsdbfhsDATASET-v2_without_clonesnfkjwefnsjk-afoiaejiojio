//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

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

Card deck[NUM_CARDS];

void initializeDeck() {
    char suits[] = {'H', 'D', 'C', 'S'}; // Hearts, Diamonds, Clubs, Spades
    char values[] = {'2', '3', '4', '5', '6', '7', '8', '9', 'T', 'J', 'Q', 'K', 'A'};
    int index = 0;

    for(int i = 0; i < 4; i++) {
        for(int j = 0; j < 13; j++) {
            deck[index].suit = suits[i];
            deck[index].value = values[j];
            index++;
        }
    }
}

void shuffleDeck() {
    srand(time(NULL));
    for (int i = 0; i < NUM_CARDS; i++) {
        int r = rand() % NUM_CARDS;
        Card temp = deck[i];
        deck[i] = deck[r];
        deck[r] = temp;
    }
}

void dealCards(Player players[]) {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = 0; j < HAND_SIZE; j++) {
            players[i].hand[j] = deck[i * HAND_SIZE + j];
        }
        players[i].score = 0; // Reset score
    }
}

void printCard(Card card) {
    printf("%c%c ", card.value, card.suit);
}

void printPlayerHand(Player player) {
    printf("Player Hand: ");
    for (int i = 0; i < HAND_SIZE; i++) {
        printCard(player.hand[i]);
    }
    printf("\n");
}

int evaluateScore(Player player) {
    int score = 0;
    int valueCount[15] = {0}; // For 2-10, J, Q, K, A (indices 2-14)

    for (int i = 0; i < HAND_SIZE; i++) {
        char value = player.hand[i].value;
        if (value >= '2' && value <= '9') {
            valueCount[value - '2']++;
        } else if (value == 'T') {
            valueCount[8]++;
        } else if (value == 'J') {
            valueCount[9]++;
        } else if (value == 'Q') {
            valueCount[10]++;
        } else if (value == 'K') {
            valueCount[11]++;
        } else if (value == 'A') {
            valueCount[12]++;
        }
    }

    for (int i = 0; i < 15; i++) {
        if (valueCount[i] == 2) {
            score += 2; // Pairs
        } else if (valueCount[i] == 3) {
            score += 3; // Trips
        } else if (valueCount[i] == 4) {
            score += 4; // Quads
        }
    }

    return score;
}

void determineWinner(Player players[]) {
    int highestScoreIndex = 0;

    for (int i = 1; i < NUM_PLAYERS; i++) {
        if (players[i].score > players[highestScoreIndex].score) {
            highestScoreIndex = i;
        }
    }

    printf("Player %d wins with a score of %d!\n", highestScoreIndex + 1, players[highestScoreIndex].score);
}

int main() {
    Player players[NUM_PLAYERS];

    initializeDeck();
    shuffleDeck();
    dealCards(players);

    for (int i = 0; i < NUM_PLAYERS; i++) {
        printPlayerHand(players[i]);
        players[i].score = evaluateScore(players[i]);
    }

    determineWinner(players);
    return 0;
}