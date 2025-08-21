//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_PLAYERS 4
#define CARDS_IN_HAND 5
#define DECK_SIZE 52

typedef struct {
    char* suit;
    char* rank;
} Card;

typedef struct {
    Card hand[CARDS_IN_HAND];
    int score;
} Player;

const char* suits[] = { "Hearts", "Diamonds", "Clubs", "Spades" };
const char* ranks[] = { "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A" };

Card deck[DECK_SIZE];
Player players[NUM_PLAYERS];

void initializeDeck() {
    int index = 0;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 13; j++) {
            deck[index].suit = (char*)suits[i];
            deck[index].rank = (char*)ranks[j];
            index++;
        }
    }
}

void shuffleDeck() {
    srand(time(NULL));
    for (int i = 0; i < DECK_SIZE; i++) {
        int j = rand() % DECK_SIZE;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void dealCards() {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("Dealing to Player %d:\n", i + 1);
        for (int j = 0; j < CARDS_IN_HAND; j++) {
            players[i].hand[j] = deck[i * CARDS_IN_HAND + j];
            printf("  %s of %s\n", players[i].hand[j].rank, players[i].hand[j].suit);
        }
    }
}

int calculateScore(Player *player) {
    int score = 0;
    for (int i = 0; i < CARDS_IN_HAND; i++) {
        if (strcmp(player->hand[i].rank, "2") == 0) score += 2;
        else if (strcmp(player->hand[i].rank, "3") == 0) score += 3;
        else if (strcmp(player->hand[i].rank, "4") == 0) score += 4;
        else if (strcmp(player->hand[i].rank, "5") == 0) score += 5;
        else if (strcmp(player->hand[i].rank, "6") == 0) score += 6;
        else if (strcmp(player->hand[i].rank, "7") == 0) score += 7;
        else if (strcmp(player->hand[i].rank, "8") == 0) score += 8;
        else if (strcmp(player->hand[i].rank, "9") == 0) score += 9;
        else if (strcmp(player->hand[i].rank, "10") == 0) score += 10;
        else if (strcmp(player->hand[i].rank, "J") == 0) score += 11;
        else if (strcmp(player->hand[i].rank, "Q") == 0) score += 12;
        else if (strcmp(player->hand[i].rank, "K") == 0) score += 13;
        else if (strcmp(player->hand[i].rank, "A") == 0) score += 14;
    }
    return score;
}

void determineWinner() {
    int highestScore = 0;
    int winnerIndex = -1;
    for (int i = 0; i < NUM_PLAYERS; i++) {
        players[i].score = calculateScore(&players[i]);
        printf("Player %d's score: %d\n", i + 1, players[i].score);
        if (players[i].score > highestScore) {
            highestScore = players[i].score;
            winnerIndex = i;
        }
    }
    printf("Player %d wins with a score of %d!\n", winnerIndex + 1, highestScore);
}

int main() {
    initializeDeck();
    shuffleDeck();
    dealCards();
    determineWinner();
    return 0;
}