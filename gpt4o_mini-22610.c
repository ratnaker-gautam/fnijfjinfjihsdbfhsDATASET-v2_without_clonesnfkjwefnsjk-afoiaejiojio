//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARDS 52
#define NUM_PLAYERS 2

typedef struct {
    int rank;
    char suit;
} Card;

typedef struct {
    Card hand[5];
    int bet;
} Player;

Card deck[NUM_CARDS];
Player players[NUM_PLAYERS];

char suits[] = {'H', 'D', 'C', 'S'};
char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};

void initDeck() {
    int index = 0; 
    for (int s = 0; s < 4; s++) {  
        for (int r = 0; r < 13; r++) {
            deck[index].rank = r;
            deck[index].suit = suits[s];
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

void dealCards() {
    for (int p = 0; p < NUM_PLAYERS; p++) {
        for (int c = 0; c < 5; c++) {
            players[p].hand[c] = deck[p * 5 + c];
        }
        players[p].bet = 0;
    }
}

void printHand(Player player) {
    for (int i = 0; i < 5; i++) {
        printf("%s%c ", ranks[player.hand[i].rank], player.hand[i].suit);
    }
    printf("\n");
}

int calculateHandValue(Player player) {
    int value = 0;
    for (int i = 0; i < 5; i++) {
        value += player.hand[i].rank + 2; // Assuming 2 is the lowest value
    }
    return value;
}

void placeBets() {
    for (int p = 0; p < NUM_PLAYERS; p++) {
        printf("Player %d, enter your bet: ", p + 1);
        scanf("%d", &players[p].bet);
    }
}

void determineWinner() {
    int winner = 0;
    int maxValue = calculateHandValue(players[0]);

    for (int p = 1; p < NUM_PLAYERS; p++) {
        int currentValue = calculateHandValue(players[p]);

        if (currentValue > maxValue) {
            maxValue = currentValue;
            winner = p;
        }
    }
    printf("Player %d wins with hand value %d!\n", winner + 1, maxValue);
}

int main() {
    srand(time(NULL));
    initDeck();
    shuffleDeck();

    printf("Welcome to the Poker Game!\n");
    dealCards();

    for (int p = 0; p < NUM_PLAYERS; p++) {
        printf("Player %d's hand: ", p + 1);
        printHand(players[p]);
    }

    placeBets();
    determineWinner();

    return 0;
}