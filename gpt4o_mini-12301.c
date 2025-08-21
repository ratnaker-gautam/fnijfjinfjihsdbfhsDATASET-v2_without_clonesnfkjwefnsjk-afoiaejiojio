//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_CARDS_IN_HAND 5
#define NUM_CARDS_IN_DECK 52
#define NUM_PLAYERS 2

typedef struct {
    char rank[3];
    char suit;
} Card;

typedef struct {
    Card hand[NUM_CARDS_IN_HAND];
    int score;
} Player;

Card deck[NUM_CARDS_IN_DECK];
Player players[NUM_PLAYERS];

void shuffleDeck() {
    for (int i = 0; i < NUM_CARDS_IN_DECK; i++) {
        strcpy(deck[i].rank, "2");
        deck[i].suit = "SHDC"[rand() % 4]; // 'S', 'H', 'D', 'C'
        if (i < 13) { strcpy(deck[i].rank, "23456789TJQKA"[i]); } // Ranks from 2 to A
    }
    for (int i = 0; i < NUM_CARDS_IN_DECK; i++) {
        int randIndex = rand() % NUM_CARDS_IN_DECK;
        Card temp = deck[i];
        deck[i] = deck[randIndex];
        deck[randIndex] = temp;
    }
}

void dealCards() {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = 0; j < NUM_CARDS_IN_HAND; j++) {
            players[i].hand[j] = deck[i * NUM_CARDS_IN_HAND + j];
        }
    }
}

void printHand(Player player) {
    printf("Hand: ");
    for (int i = 0; i < NUM_CARDS_IN_HAND; i++) {
        printf("%s%c ", player.hand[i].rank, player.hand[i].suit);
    }
    printf("\n");
}

int calculateScore(Player player) {
    // Simple scoring based on high card (not a full poker score calculation)
    return 0; // Placeholder for scoring logic
}

void determineWinner() {
    Player winner = players[0];
    for (int i = 1; i < NUM_PLAYERS; i++) {
        players[i].score = calculateScore(players[i]);
        if (players[i].score > winner.score) {
            winner = players[i];
        }
    }
    printf("Player %d wins!\n", winner.score);
}

void playRound() {
    shuffleDeck();
    dealCards();
    
    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("Player %d:\n", i + 1);
        printHand(players[i]);
    }
    
    determineWinner();
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    printf("Welcome to the Poker Game!\n");
    for (int i = 0; i < NUM_PLAYERS; i++) {
        players[i].score = 0; // Initialize scores
    }
    
    char playAgain;

    do {
        playRound();
        printf("Do you want to play another round? (y/n): ");
        scanf(" %c", &playAgain);
    } while(playAgain == 'y' || playAgain == 'Y');

    printf("Thanks for playing poker!\n");
    return 0;
}