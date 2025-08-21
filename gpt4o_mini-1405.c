//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARDS 52
#define NUM_PLAYERS 2
#define HAND_SIZE 5
#define MAX_BET 100

typedef struct {
    char suit;
    char rank;
} Card;

typedef struct {
    Card hand[HAND_SIZE];
    int chips;
    int bet;
} Player;

Card deck[NUM_CARDS];
Player players[NUM_PLAYERS];

void initializeDeck() {
    char suits[] = {'H', 'D', 'S', 'C'};
    char ranks[] = {'2', '3', '4', '5', '6', '7', '8', '9', 'T', 'J', 'Q', 'K', 'A'};
    int index = 0;

    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 13; j++) {
            deck[index].suit = suits[i];
            deck[index].rank = ranks[j];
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
    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = 0; j < HAND_SIZE; j++) {
            players[i].hand[j] = deck[i * HAND_SIZE + j];
        }
    }
}

void printHand(Player player) {
    printf("Hand: ");
    for (int i = 0; i < HAND_SIZE; i++) {
        printf("%c%c ", player.hand[i].rank, player.hand[i].suit);
    }
    printf("\n");
}

void playerBet(int playerIndex) {
    int bet;
    printf("Player %d, you have %d chips. Enter your bet (0 to fold, max %d): ", playerIndex + 1, players[playerIndex].chips, MAX_BET);
    scanf("%d", &bet);

    if (bet > MAX_BET) {
        printf("Bet exceeds max limit. Please try again.\n");
        playerBet(playerIndex);
    } else if (bet > players[playerIndex].chips) {
        printf("Insufficient chips. You can only bet up to %d chips.\n", players[playerIndex].chips);
        playerBet(playerIndex);
    } else {
        players[playerIndex].bet = bet;
        players[playerIndex].chips -= bet;
    }
}

void evaluateWinner() {
    // This function is simplified: for this example, we will assume the player with the higher card will win.
    int player1Value = players[0].hand[0].rank; // Just using the first card for simplicity
    int player2Value = players[1].hand[0].rank;

    printf("\n----- Results -----\n");
    printf("Player 1 Hand: ");
    printHand(players[0]);
    printf("Player 2 Hand: ");
    printHand(players[1]);

    if (player1Value > player2Value) {
        printf("Player 1 wins the pot of %d chips!\n", players[0].bet + players[1].bet);
    } else if (player1Value < player2Value) {
        printf("Player 2 wins the pot of %d chips!\n", players[0].bet + players[1].bet);
    } else {
        printf("It's a tie! Both players receive their bets back.\n");
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < NUM_PLAYERS; i++) {
        players[i].chips = 500; // Each player starts with 500 chips
        players[i].bet = 0;
    }
    
    initializeDeck();
    shuffleDeck();
    dealCards();

    for (int i = 0; i < NUM_PLAYERS; i++) {
        playerBet(i);
    }

    evaluateWinner();

    return 0;
}