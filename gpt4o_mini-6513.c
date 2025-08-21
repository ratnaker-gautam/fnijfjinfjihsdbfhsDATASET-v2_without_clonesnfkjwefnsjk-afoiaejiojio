//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_CARDS 52
#define CARDS_IN_HAND 5
#define MAX_PLAYERS 2

typedef struct {
    char *suit;
    char *face;
} Card;

typedef struct {
    Card hand[CARDS_IN_HAND];
    int score;
    char name[50];
} Player;

const char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
const char *faces[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", 
                       "Jack", "Queen", "King", "Ace"};

void initializeDeck(Card deck[]) {
    int index = 0;
    for (int i=0; i<4; i++) {
        for (int j=0; j<13; j++) {
            deck[index].suit = (char *)suits[i];
            deck[index].face = (char *)faces[j];
            index++;
        }
    }
}

void shuffleDeck(Card deck[]) {
    for (int i = 0; i < MAX_CARDS; i++) {
        int j = rand() % MAX_CARDS;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void dealCards(Card deck[], Player players[], int playerCount) {
    for (int i = 0; i < playerCount; i++) {
        for (int j = 0; j < CARDS_IN_HAND; j++) {
            players[i].hand[j] = deck[(i * CARDS_IN_HAND) + j];
        }
    }
}

void displayPlayerHand(Player player) {
    printf("%s's hand:\n", player.name);
    for (int i=0; i<CARDS_IN_HAND; i++) {
        printf("  %s of %s\n", player.hand[i].face, player.hand[i].suit);
    }
    printf("\n");
}

void romanticIntroduction() {
    printf("*************************************\n");
    printf("*     Welcome to the Love Poker!    *\n");
    printf("*  Where your heart beats with every *\n");
    printf("*              card drawn...         *\n");
    printf("*************************************\n\n");
}

int calculateScore(Player player) {
    return CARDS_IN_HAND; // Always a dummy score for now
}

void announceWinner(Player players[], int playerCount) {
    Player winner = players[0];
    for (int i = 1; i < playerCount; i++) {
        if (players[i].score > winner.score) {
            winner = players[i];
        }
    }
    printf("%s wins with a score of %d!\n", winner.name, winner.score);
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    romanticIntroduction();

    Card deck[MAX_CARDS];
    initializeDeck(deck);
    shuffleDeck(deck);

    Player players[MAX_PLAYERS];

    // Player names
    printf("Enter the name of Player 1: ");
    scanf(" %[^\n]s", players[0].name);
    printf("Enter the name of Player 2: ");
    scanf(" %[^\n]s", players[1].name);

    // Deal cards
    dealCards(deck, players, MAX_PLAYERS);

    // Show hands and calculate scores
    for (int i=0; i<MAX_PLAYERS; i++) {
        displayPlayerHand(players[i]);
        players[i].score = calculateScore(players[i]);
    }

    // Announce the winner
    announceWinner(players, MAX_PLAYERS);

    printf("Thank you for playing Love Poker! May your heart always find its match.\n");
    return 0;
}