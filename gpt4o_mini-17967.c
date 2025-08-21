//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_CARDS 52
#define HAND_SIZE 5
#define NUM_PLAYERS 2

typedef struct {
    char *suit;
    char *rank;
} Card;

typedef struct {
    Card hand[HAND_SIZE];
} Player;

Card deck[NUM_CARDS];
Player players[NUM_PLAYERS];

// Function Prototypes
void initializeDeck();
void shuffleDeck();
void dealCards();
void printHand(Player player);
int evaluateHand(Player player);
void displayWinner(int winner);

int main() {
    srand(time(0));
    initializeDeck();
    shuffleDeck();
    dealCards();

    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("Player %d's Hand:\n", i + 1);
        printHand(players[i]);
    }

    int winner = evaluateHand(players[0]) < evaluateHand(players[1]) ? 1 : 2;
    displayWinner(winner);

    return 0;
}

void initializeDeck() {
    char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
    char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};

    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 13; j++) {
            deck[i * 13 + j].suit = suits[i];
            deck[i * 13 + j].rank = ranks[j];
        }
    }
}

void shuffleDeck() {
    for (int i = 0; i < NUM_CARDS; i++) {
        int j = rand() % NUM_CARDS;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void dealCards() {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = 0; j < HAND_SIZE; j++) {
            players[i].hand[j] = deck[i * HAND_SIZE + j];
        }
    }
}

void printHand(Player player) {
    for (int i = 0; i < HAND_SIZE; i++) {
        printf("%s of %s\n", player.hand[i].rank, player.hand[i].suit);
    }
    printf("\n");
}

int evaluateHand(Player player) {
    // Simple evaluation based on high card for demonstration purposes
    int handValue = 0;
    for (int i = 0; i < HAND_SIZE; i++) {
        char *rank = player.hand[i].rank;
        if (strcmp(rank, "2") == 0) handValue += 2;
        else if (strcmp(rank, "3") == 0) handValue += 3;
        else if (strcmp(rank, "4") == 0) handValue += 4;
        else if (strcmp(rank, "5") == 0) handValue += 5;
        else if (strcmp(rank, "6") == 0) handValue += 6;
        else if (strcmp(rank, "7") == 0) handValue += 7;
        else if (strcmp(rank, "8") == 0) handValue += 8;
        else if (strcmp(rank, "9") == 0) handValue += 9;
        else if (strcmp(rank, "10") == 0) handValue += 10;
        else if (strcmp(rank, "J") == 0) handValue += 11;
        else if (strcmp(rank, "Q") == 0) handValue += 12;
        else if (strcmp(rank, "K") == 0) handValue += 13;
        else if (strcmp(rank, "A") == 0) handValue += 14;
    }
    return handValue;
}

void displayWinner(int winner) {
    printf("Player %d wins!\n", winner);
}