//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_CARDS 52
#define NUM_PLAYERS 2
#define HAND_SIZE 5

typedef struct {
    char *suit;
    char *rank;
} Card;

typedef struct {
    Card hand[HAND_SIZE];
    char *name;
} Player;

const char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
const char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};

Card deck[NUM_CARDS];
Player players[NUM_PLAYERS];

void initializeDeck() {
    int index = 0;
    for(int i = 0; i < 4; i++) {
        for(int j = 0; j < 13; j++) {
            deck[index].suit = (char *)suits[i];
            deck[index].rank = (char *)ranks[j];
            index++;
        }
    }
}

void shuffleDeck() {
    for(int i = 0; i < NUM_CARDS; i++) {
        int j = rand() % NUM_CARDS;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void dealCards() {
    for(int i = 0; i < NUM_PLAYERS; i++) {
        for(int j = 0; j < HAND_SIZE; j++) {
            players[i].hand[j] = deck[i * HAND_SIZE + j];
        }
    }
}

void printHand(Player player) {
    printf("%s's hand: ", player.name);
    for(int i = 0; i < HAND_SIZE; i++) {
        printf("%s of %s", player.hand[i].rank, player.hand[i].suit);
        if(i < HAND_SIZE - 1) printf(", ");
    }
    printf("\n");
}

void declareWinner() {
    // For simplicity, the winner is chosen randomly
    int winningPlayer = rand() % NUM_PLAYERS;
    printf("Holmes states: 'The winner is... %s!'\n", players[winningPlayer].name);
}

void setupPlayers() {
    players[0].name = "Sherlock Holmes";
    players[1].name = "Dr. John Watson";
}

void playPokerGame() {
    printf("Welcome to the Great Poker Game of Baker Street!\n");
    printf("Our esteemed players today are: %s and %s.\n\n", players[0].name, players[1].name);
    
    initializeDeck();
    shuffleDeck();
    dealCards();
    
    for(int i = 0; i < NUM_PLAYERS; i++) {
        printHand(players[i]);
    }

    declareWinner();
}

int main() {
    srand(time(NULL)); // Seed for random number generator
    setupPlayers();
    playPokerGame();
    return 0;
}