//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_CARDS 52
#define NUM_PLAYERS 2
#define HAND_SIZE 5

const char *SUITS[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
const char *RANKS[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};
const char *PLAYER_NAMES[] = {"Cypher", "NeuroLink"};

typedef struct {
    char rank[3];
    char suit[10];
} Card;

typedef struct {
    Card hand[HAND_SIZE];
} Player;

Card deck[NUM_CARDS];
Player players[NUM_PLAYERS];

void initializeDeck() {
    int index = 0;
    for (int suit = 0; suit < 4; suit++) {
        for (int rank = 0; rank < 13; rank++) {
            snprintf(deck[index].rank, sizeof(deck[index].rank), "%s", RANKS[rank]);
            snprintf(deck[index].suit, sizeof(deck[index].suit), "%s", SUITS[suit]);
            index++;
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

void displayHand(Player player) {
    for (int i = 0; i < HAND_SIZE; i++) {
        printf("%s of %s\n", player.hand[i].rank, player.hand[i].suit);
    }
    printf("\n");
}

void displayWelcomeMessage() {
    printf("Welcome to CyberPoker.\n");
    printf("The stakes are high and the neon lights flicker in the fog.\n\n");
}

char *calculateWinner() {
    srand(time(0));
    int winnerIndex = rand() % NUM_PLAYERS;
    return PLAYER_NAMES[winnerIndex];
}

int main() {
    srand(time(0));
    
    displayWelcomeMessage();
    
    initializeDeck();
    shuffleDeck();
    dealCards();

    printf("Your hand, Cypher:\n");
    displayHand(players[0]);
    
    printf("NeuroLink's hand:\n");
    displayHand(players[1]);
    
    char *winner = calculateWinner();
    printf("The winner is... %s!\n", winner);
    printf("In the dark alleys of Neon City, fortune favors the bold!\n");
    
    return 0;
}