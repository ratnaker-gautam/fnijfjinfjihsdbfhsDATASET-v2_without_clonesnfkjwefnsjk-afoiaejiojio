//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define DECK_SIZE 52
#define HAND_SIZE 5
#define NUM_PLAYERS 2

typedef struct {
    char value[3];
    char suit[9];
} Card;

typedef struct {
    Card hand[HAND_SIZE];
    int totalBet;
} Player;

Card deck[DECK_SIZE];
Player players[NUM_PLAYERS];

void initializeDeck() {
    char *values[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};
    char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
    int index = 0;

    for (int i = 0; i < 13; i++) {
        for (int j = 0; j < 4; j++) {
            strcpy(deck[index].value, values[i]);
            strcpy(deck[index].suit, suits[j]);
            index++;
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

void dealCards() {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = 0; j < HAND_SIZE; j++) {
            players[i].hand[j] = deck[i * HAND_SIZE + j];
        }
        players[i].totalBet = 0;
    }
}

void printHand(int playerIndex) {
    printf("Player %d's hand:\n", playerIndex + 1);
    for (int i = 0; i < HAND_SIZE; i++) {
        printf("%s of %s\n", players[playerIndex].hand[i].value, players[playerIndex].hand[i].suit);
    }
}

void bet(int playerIndex) {
    int amount;
    printf("Player %d, enter your bet amount: ", playerIndex + 1);
    scanf("%d", &amount);
    players[playerIndex].totalBet += amount;
}

void displayTotalBets() {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("Player %d total bet: %d\n", i + 1, players[i].totalBet);
    }
}

void checkForFold(int playerIndex) {
    char choice;
    printf("Player %d, do you want to fold? (y/n): ", playerIndex + 1);
    scanf(" %c", &choice);
    if (choice == 'y' || choice == 'Y') {
        printf("Player %d folds. They forfeit the round.\n", playerIndex + 1);
        players[playerIndex].totalBet = -1; // Indicating fold
    }
}

void determineWinner() {
    int winnerIndex = 0;
    for (int i = 1; i < NUM_PLAYERS; i++) {
        if (players[i].totalBet > players[winnerIndex].totalBet) {
            winnerIndex = i;
        }
    }
    printf("Player %d wins with a bet of %d!\n", winnerIndex + 1, players[winnerIndex].totalBet);
}

int main() {
    initializeDeck();
    shuffleDeck();
    dealCards();

    // Game Loop
    for (int i = 0; i < NUM_PLAYERS; i++) {
        printHand(i);
        bet(i);
        checkForFold(i);
    }

    displayTotalBets();
    determineWinner();

    return 0;
}