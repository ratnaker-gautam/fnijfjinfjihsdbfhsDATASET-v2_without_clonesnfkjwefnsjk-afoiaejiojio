//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_PLAYERS 4
#define CARDS_IN_HAND 5
#define DECK_SIZE 52

typedef struct {
    char rank[3];
    char suit[10];
} Card;

typedef struct {
    Card hand[CARDS_IN_HAND];
    int playerID;
} Player;

Card deck[DECK_SIZE];
int topCardIndex = 0;

void initializeDeck() {
    const char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};
    const char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};

    for (int i = 0; i < 13; i++) {
        for (int j = 0; j < 4; j++) {
            snprintf(deck[i * 4 + j].rank, sizeof(deck[i * 4 + j].rank), "%s", ranks[i]);
            snprintf(deck[i * 4 + j].suit, sizeof(deck[i * 4 + j].suit), "%s", suits[j]);
        }
    }
}

void shuffleDeck() {
    for (int i = 0; i < DECK_SIZE; i++) {
        int r = rand() % DECK_SIZE;
        Card temp = deck[i];
        deck[i] = deck[r];
        deck[r] = temp;
    }
}

void dealCards(Player *players, int numPlayers) {
    for (int i = 0; i < numPlayers; i++) {
        for (int j = 0; j < CARDS_IN_HAND; j++) {
            players[i].hand[j] = deck[topCardIndex++];
        }
        players[i].playerID = i + 1;
    }
}

void printHand(Player p) {
    printf("Player %d's hand:\n", p.playerID);
    for (int i = 0; i < CARDS_IN_HAND; i++) {
        printf("%s of %s\n", p.hand[i].rank, p.hand[i].suit);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    initializeDeck();
    shuffleDeck();

    Player players[MAX_PLAYERS];
    printf("Welcome to the Artistic Poker Game!\n\n");

    int numPlayers;
    printf("Enter number of players (2-4): ");
    scanf("%d", &numPlayers);

    if (numPlayers < 2 || numPlayers > MAX_PLAYERS) {
        printf("Invalid number of players!\n");
        return 1;
    }

    dealCards(players, numPlayers);
    
    for (int i = 0; i < numPlayers; i++) {
        printHand(players[i]);
    }

    printf("Let the poker game begin!\n");
    // Game logic for betting, folding, etc., would go here.
    
    return 0;
}