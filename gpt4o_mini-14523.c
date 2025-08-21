//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define DECK_SIZE 52
#define HAND_SIZE 5
#define NUM_PLAYERS 2

const char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
const char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "Jack", "Queen", "King", "Ace"};

typedef struct {
    int rank;
    int suit;
} Card;

typedef struct {
    Card hand[HAND_SIZE];
} Player;

Card deck[DECK_SIZE];
Player players[NUM_PLAYERS];

void initializeDeck() {
    int index = 0;
    for (int suit = 0; suit < 4; suit++) {
        for (int rank = 0; rank < 13; rank++) {
            deck[index].rank = rank;
            deck[index].suit = suit;
            index++;
        }
    }
}

void shuffleDeck() {
    for (int i = 0; i < DECK_SIZE; i++) {
        int randomIndex = rand() % DECK_SIZE;
        Card temp = deck[i];
        deck[i] = deck[randomIndex];
        deck[randomIndex] = temp;
    }
}

void dealHands() {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = 0; j < HAND_SIZE; j++) {
            players[i].hand[j] = deck[i * HAND_SIZE + j];
        }
    }
}

void printHand(Player player, int playerNum) {
    printf("Player %d's Hand:\n", playerNum + 1);
    for (int i = 0; i < HAND_SIZE; i++) {
        printf("%s of %s\n", ranks[player.hand[i].rank], suits[player.hand[i].suit]);
    }
}

int getHighestCard(Player player) {
    int highestRank = -1;
    for (int i = 0; i < HAND_SIZE; i++) {
        if (player.hand[i].rank > highestRank) {
            highestRank = player.hand[i].rank;
        }
    }
    return highestRank;
}

void determineWinner() {
    int highestCard = -1;
    int winner = -1;
    for (int i = 0; i < NUM_PLAYERS; i++) {
        int playerHighestCard = getHighestCard(players[i]);
        if (playerHighestCard > highestCard) {
            highestCard = playerHighestCard;
            winner = i;
        }
    }
    printf("Player %d wins with a %s!\n", winner + 1, ranks[highestCard]);
}

int main() {
    srand(time(NULL));
    initializeDeck();
    shuffleDeck();
    dealHands();

    for (int i = 0; i < NUM_PLAYERS; i++) {
        printHand(players[i], i);
    }

    determineWinner();
    return 0;
}