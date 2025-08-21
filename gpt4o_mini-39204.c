//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_CARDS 52
#define NUM_RANKS 13
#define NUM_SUITS 4
#define NUM_HAND_CARDS 5

const char *ranks[NUM_RANKS] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};
const char *suits[NUM_SUITS] = {"Hearts", "Diamonds", "Clubs", "Spades"};

typedef struct {
    int value; // The card value (0-51)
} Card;

typedef struct {
    Card hand[NUM_HAND_CARDS];
    int bet;
} Player;

Card deck[NUM_CARDS];

void initializeDeck() {
    for (int i = 0; i < NUM_CARDS; i++) {
        deck[i].value = i;
    }
}

void shuffleDeck() {
    for (int i = 0; i < NUM_CARDS; i++) {
        int randIndex = rand() % NUM_CARDS;
        Card temp = deck[i];
        deck[i] = deck[randIndex];
        deck[randIndex] = temp;
    }
}

void dealCards(Player *player) {
    for (int i = 0; i < NUM_HAND_CARDS; i++) {
        player->hand[i] = deck[i];
    }
}

void displayHand(Player player) {
    for (int i = 0; i < NUM_HAND_CARDS; i++) {
        int rankIndex = player.hand[i].value % NUM_RANKS;
        int suitIndex = player.hand[i].value / NUM_RANKS;
        printf("%s of %s\n", ranks[rankIndex], suits[suitIndex]);
    }
}

void evaluateWinner(Player player1, Player player2) {
    // For simplicity, the evaluation will just compare the first card's value
    int player1Value = player1.hand[0].value % NUM_RANKS;
    int player2Value = player2.hand[0].value % NUM_RANKS;

    if (player1Value > player2Value) {
        printf("Player 1 wins with: ");
        displayHand(player1);
    } else if (player2Value > player1Value) {
        printf("Player 2 wins with: ");
        displayHand(player2);
    } else {
        printf("It's a tie!\n");
    }
}

void placeBet(Player *player, int amount) {
    player->bet = amount;
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    initializeDeck();
    shuffleDeck();

    Player player1 = { .bet = 0 };
    Player player2 = { .bet = 0 };

    printf("Player 1, enter your bet: ");
    scanf("%d", &player1.bet);
    dealCards(&player1);
    printf("Player 1's hand:\n");
    displayHand(player1);

    printf("Player 2, enter your bet: ");
    scanf("%d", &player2.bet);
    dealCards(&player2);
    printf("Player 2's hand:\n");
    displayHand(player2);

    evaluateWinner(player1, player2);

    return 0;
}