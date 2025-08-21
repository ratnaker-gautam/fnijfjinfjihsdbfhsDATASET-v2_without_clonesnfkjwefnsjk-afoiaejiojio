//LLAMA2-13B DATASET v1.0 Category: Poker Game ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Global variables
const int N_PLAYERS = 5;
const int DECK_SIZE = 52;
const int HAND_SIZE = 5;
const char *SUITS[] = {"Hearts", "Clubs", "Diamonds", "Spades"};
const char *RANKS[] = {"Ace", "Two", "Three", "Four", "Five", "Six", "Seven", "Eight", "Nine", "Ten", "Jack", "Queen", "King"};

// Function prototypes
void shuffleDeck(int deck[DECK_SIZE]);
int dealHands(int deck[DECK_SIZE], int players[N_PLAYERS][HAND_SIZE]);
void printHands(int players[N_PLAYERS][HAND_SIZE]);
int compareHands(int player1[HAND_SIZE], int player2[HAND_SIZE]);

int main() {
    // Initialize deck and players
    int deck[DECK_SIZE];
    int players[N_PLAYERS][HAND_SIZE];

    // Shuffle the deck
    shuffleDeck(deck);

    // Deal hands to players
    dealHands(deck, players);

    // Print hands
    printHands(players);

    // Compare hands and determine winner
    int winner = compareHands(players[0], players[1]);

    // Print winner
    if (winner == 0) {
        printf("No one won! 😱\n");
    } else if (winner == 1) {
        printf("Player 1 won! 😎\n");
    } else if (winner == 2) {
        printf("Player 2 won! 😈\n");
    } else {
        printf("Player %d won! 😱\n", winner);
    }

    return 0;
}

// Function to shuffle the deck
void shuffleDeck(int deck[DECK_SIZE]) {
    int i, j, temp;

    for (i = 0; i < DECK_SIZE; i++) {
        for (j = i + 1; j < DECK_SIZE; j++) {
            temp = deck[i];
            deck[i] = deck[j];
            deck[j] = temp;
        }
    }
}

// Function to deal hands to players
int dealHands(int deck[DECK_SIZE], int players[N_PLAYERS][HAND_SIZE]) {
    int i, j;

    for (i = 0; i < N_PLAYERS; i++) {
        for (j = 0; j < HAND_SIZE; j++) {
            players[i][j] = deck[i * HAND_SIZE + j];
        }
    }

    return 0;
}

// Function to print hands
void printHands(int players[N_PLAYERS][HAND_SIZE]) {
    int i, j;

    for (i = 0; i < N_PLAYERS; i++) {
        for (j = 0; j < HAND_SIZE; j++) {
            printf("%s of %s", RANKS[players[i][j]], SUITS[players[i][j]]);
        }
        printf("\n");
    }
}

// Function to compare hands and determine winner
int compareHands(int player1[HAND_SIZE], int player2[HAND_SIZE]) {
    int i, j;

    for (i = 0; i < HAND_SIZE; i++) {
        if (player1[i] > player2[i]) {
            return 1; // player1 wins
        } else if (player1[i] < player2[i]) {
            return 2; // player2 wins
        }
    }

    return 0; // no one wins
}