//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: Donald Knuth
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

Card deck[NUM_CARDS];
int deckIndex = 0;

void initializeDeck() {
    char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};
    char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};

    int index = 0;
    for(int i = 0; i < 13; i++) {
        for(int j = 0; j < 4; j++) {
            deck[index].rank = ranks[i];
            deck[index].suit = suits[j];
            index++;
        }
    }
}

void shuffleDeck() {
    for (int i = 0; i < NUM_CARDS; i++) {
        int r = rand() % NUM_CARDS;
        Card temp = deck[i];
        deck[i] = deck[r];
        deck[r] = temp;
    }
}

void dealCards(Card hand[HAND_SIZE]) {
    for (int i = 0; i < HAND_SIZE; i++) {
        hand[i] = deck[deckIndex++];
    }
}

void printHand(Card hand[HAND_SIZE]) {
    for (int i = 0; i < HAND_SIZE; i++) {
        printf("%s of %s\n", hand[i].rank, hand[i].suit);
    }
    printf("\n");
}

int evaluateHand(Card hand[HAND_SIZE]) {
    // A simple hand evaluation based on the highest card
    int values[15] = {0}; // 2-10, J, Q, K, A are 2-14
    for (int i = 0; i < HAND_SIZE; i++) {
        if (strcmp(hand[i].rank, "2") == 0) values[2]++;
        else if (strcmp(hand[i].rank, "3") == 0) values[3]++;
        else if (strcmp(hand[i].rank, "4") == 0) values[4]++;
        else if (strcmp(hand[i].rank, "5") == 0) values[5]++;
        else if (strcmp(hand[i].rank, "6") == 0) values[6]++;
        else if (strcmp(hand[i].rank, "7") == 0) values[7]++;
        else if (strcmp(hand[i].rank, "8") == 0) values[8]++;
        else if (strcmp(hand[i].rank, "9") == 0) values[9]++;
        else if (strcmp(hand[i].rank, "10") == 0) values[10]++;
        else if (strcmp(hand[i].rank, "J") == 0) values[11]++;
        else if (strcmp(hand[i].rank, "Q") == 0) values[12]++;
        else if (strcmp(hand[i].rank, "K") == 0) values[13]++;
        else if (strcmp(hand[i].rank, "A") == 0) values[14]++;
    }
    for (int i = 14; i >= 0; i--) {
        if (values[i] > 0) {
            return i; // Return highest value card
        }
    }
    return -1; // Invalid hand
}

void playPoker() {
    srand(time(NULL));
    initializeDeck();
    shuffleDeck();

    Card playerHands[NUM_PLAYERS][HAND_SIZE];

    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("Dealing cards to Player %d:\n", i + 1);
        dealCards(playerHands[i]);
        printHand(playerHands[i]);
    }

    // Evaluate hands and determine winner
    int scores[NUM_PLAYERS];
    for (int i = 0; i < NUM_PLAYERS; i++) {
        scores[i] = evaluateHand(playerHands[i]);
        printf("Player %d's best card value: %d\n", i + 1, scores[i]);
    }

    if (scores[0] > scores[1]) {
        printf("Player 1 wins!\n");
    } else if (scores[1] > scores[0]) {
        printf("Player 2 wins!\n");
    } else {
        printf("It's a tie!\n");
    }
}

int main() {
    printf("Welcome to the Poker Game!\n\n");
    playPoker();
    return 0;
}