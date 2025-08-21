//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define DECK_SIZE 52
#define HAND_SIZE 2
#define PLAYERS 2
#define STR_N 20

typedef struct {
    char *rank;
    char *suit;
} Card;

typedef struct {
    Card hand[HAND_SIZE];
    char name[STR_N];
} Player;

Card deck[DECK_SIZE];
int deckIndex = 0;

void initializeDeck() {
    char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};
    char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
    
    for (int i = 0; i < 13; i++) {
        for (int j = 0; j < 4; j++) {
            deck[deckIndex].rank = ranks[i];
            deck[deckIndex].suit = suits[j];
            deckIndex++;
        }
    }
}

void shuffleDeck() {
    srand(time(NULL));
    for (int i = 0; i < DECK_SIZE; i++) {
        int r = rand() % DECK_SIZE;
        Card temp = deck[i];
        deck[i] = deck[r];
        deck[r] = temp;
    }
}

void dealCards(Player *players) {
    for (int i = 0; i < PLAYERS; i++) {
        for (int j = 0; j < HAND_SIZE; j++) {
            players[i].hand[j] = deck[--deckIndex];
        }
    }
}

void printHand(Player player) {
    printf("%s's hand:\n", player.name);
    for (int i = 0; i < HAND_SIZE; i++) {
        printf("  %s of %s\n", player.hand[i].rank, player.hand[i].suit);
    }
}

int handValue(Player player) {
    int value = 0;
    for (int i = 0; i < HAND_SIZE; i++) {
        if (strcmp(player.hand[i].rank, "A") == 0) {
            value += 14;
        } else if (strcmp(player.hand[i].rank, "K") == 0) {
            value += 13;
        } else if (strcmp(player.hand[i].rank, "Q") == 0) {
            value += 12;
        } else if (strcmp(player.hand[i].rank, "J") == 0) {
            value += 11;
        } else {
            value += atoi(player.hand[i].rank);
        }
    }
    return value;
}

void determineWinner(Player *players) {
    int winningValue = 0;
    Player winner;

    for (int i = 0; i < PLAYERS; i++) {
        int value = handValue(players[i]);
        printf("%s's total hand value: %d\n", players[i].name, value);
        if (value > winningValue) {
            winningValue = value;
            winner = players[i];
        }
    }

    printf("The winner is %s with a hand value of %d!\n", winner.name, winningValue);
}

int main() {
    Player players[PLAYERS];

    strncpy(players[0].name, "Player 1", STR_N);
    strncpy(players[1].name, "Player 2", STR_N);

    initializeDeck();
    shuffleDeck();
    deckIndex = DECK_SIZE;  // Reset deck index for dealing cards
    
    dealCards(players);
    
    for (int i = 0; i < PLAYERS; i++) {
        printHand(players[i]);
    }

    determineWinner(players);

    return 0;
}