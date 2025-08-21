//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define DECK_SIZE 52
#define HAND_SIZE 5
#define PLAYER_COUNT 2

typedef struct {
    char rank;
    char suit;
} Card;

typedef struct {
    Card hand[HAND_SIZE];
    int score;
} Player;

Card deck[DECK_SIZE];
Player players[PLAYER_COUNT];

void initializeDeck() {
    const char *ranks = "23456789TJQKA";
    const char *suits = "CDHS";
    int index = 0;

    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 13; j++) {
            deck[index].rank = ranks[j];
            deck[index].suit = suits[i];
            index++;
        }
    }
}

void shuffleDeck() {
    for (int i = 0; i < DECK_SIZE; i++) {
        int j = rand() % DECK_SIZE;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void dealHands() {
    for (int i = 0; i < PLAYER_COUNT; i++) {
        for (int j = 0; j < HAND_SIZE; j++) {
            players[i].hand[j] = deck[i * HAND_SIZE + j];
        }
        players[i].score = 0; // Reset player score
    }
}

void printCard(const Card *card) {
    printf("%c%c ", card->rank, card->suit);
}

void printHand(const Player *player) {
    printf("Hand: ");
    for (int i = 0; i < HAND_SIZE; i++) {
        printCard(&player->hand[i]);
    }
    printf("\n");
}

int evaluateHand(const Player *player) {
    // Here, we will do a very simple scoring (just the high card value).
    int score = 0;
    for (int i = 0; i < HAND_SIZE; i++) {
        if (player->hand[i].rank >= '2' && player->hand[i].rank <= '9') {
            score += player->hand[i].rank - '0';
        } else if (player->hand[i].rank == 'T') {
            score += 10;
        } else if (player->hand[i].rank == 'J') {
            score += 11;
        } else if (player->hand[i].rank == 'Q') {
            score += 12;
        } else if (player->hand[i].rank == 'K') {
            score += 13;
        } else if (player->hand[i].rank == 'A') {
            score += 14;
        }
    }
    return score;
}

void surpriseOutcome(int round) {
    if (round == 3) {
        printf("...and just when you thought it was over, the cards reveal a magical twist!\n");
    }
}

void determineWinner() {
    for (int i = 0; i < PLAYER_COUNT; i++) {
        players[i].score = evaluateHand(&players[i]);
        printf("Player %d's score: %d\n", i + 1, players[i].score);
    }

    if (players[0].score > players[1].score) {
        printf("Player 1 wins!\n");
    } else if (players[0].score < players[1].score) {
        printf("Player 2 wins!\n");
    } else {
        printf("It's a tie!\n");
    }
}

int main() {
    srand(time(NULL));
    initializeDeck();
    shuffleDeck();

    printf("Welcome to the Surprising Poker Game!\n");
    for (int round = 1; round <= 3; round++) {
        printf("Round %d:\n", round);
        dealHands();

        for (int i = 0; i < PLAYER_COUNT; i++) {
            printHand(&players[i]);
        }

        surpriseOutcome(round);
        determineWinner();
        printf("-----------------------------\n");
    }

    printf("Thank you for playing!\n");
    return 0;
}