//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_CARDS 52
#define NUM_PLAYERS 2
#define HAND_SIZE 5

typedef struct {
    char *rank;
    char *suit;
} Card;

typedef struct {
    Card hand[HAND_SIZE];
    int score;
} Player;

const char *RANKS[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};
const char *SUITS[] = {"Hearts", "Diamonds", "Clubs", "Spades"};

Card deck[NUM_CARDS];
Player players[NUM_PLAYERS];

void initializeDeck() {
    int index = 0;
    for (int i = 0; i < 13; i++) {
        for (int j = 0; j < 4; j++) {
            deck[index].rank = (char *)RANKS[i];
            deck[index].suit = (char *)SUITS[j];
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

void dealCards() {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = 0; j < HAND_SIZE; j++) {
            players[i].hand[j] = deck[i * HAND_SIZE + j];
        }
        players[i].score = 0; // Initialize player score
    }
}

void printHand(Player player) {
    printf("Hand: ");
    for (int i = 0; i < HAND_SIZE; i++) {
        printf("%s of %s ", player.hand[i].rank, player.hand[i].suit);
    }
    printf("\n");
}

void calculateScore(Player *player) {
    // Simple scoring based on the high card
    for (int i = 0; i < HAND_SIZE; i++) {
        for (int j = 0; j < 13; j++) {
            if (strcmp(player->hand[i].rank, RANKS[j]) == 0) {
                player->score += j;
                break;
            }
        }
    }
}

void determineWinner() {
    int winnerIndex = 0;

    for (int i = 1; i < NUM_PLAYERS; i++) {
        if (players[i].score > players[winnerIndex].score) {
            winnerIndex = i;
        }
    }

    printf("Player %d wins!\n", winnerIndex + 1);
}

void playPokerGame() {
    initializeDeck();
    shuffleDeck();
    dealCards();

    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("Player %d: ", i + 1);
        printHand(players[i]);
        calculateScore(&players[i]);
        printf("Score: %d\n", players[i].score);
    }

    determineWinner();
}

int main() {
    playPokerGame();
    return 0;
}