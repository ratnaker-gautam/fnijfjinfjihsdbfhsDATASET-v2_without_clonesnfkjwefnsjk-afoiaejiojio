//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARDS 5
#define NUM_SUITS 4
#define NUM_RANKS 13

typedef enum { HEARTS, DIAMONDS, CLUBS, SPADES } Suit;
typedef enum { TWO = 2, THREE, FOUR, FIVE, SIX, SEVEN, EIGHT, NINE, TEN, JACK, QUEEN, KING, ACE } Rank;

typedef struct {
    Rank rank;
    Suit suit;
} Card;

typedef struct {
    Card hand[NUM_CARDS];
} Player;

void initializeDeck(Card deck[]) {
    int index = 0;
    for (int suit = 0; suit < NUM_SUITS; suit++) {
        for (int rank = 2; rank <= 14; rank++) {
            deck[index].rank = (Rank)rank;
            deck[index].suit = (Suit)suit;
            index++;
        }
    }
}

void shuffleDeck(Card deck[]) {
    for (int i = 0; i < 52; i++) {
        int j = rand() % 52;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void dealCards(Card deck[], Player *player1, Player *player2) {
    for (int i = 0; i < NUM_CARDS; i++) {
        player1->hand[i] = deck[i];
        player2->hand[i] = deck[i + NUM_CARDS];
    }
}

void printCard(Card card) {
    const char *ranks[] = { "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A" };
    const char *suits[] = { "Hearts", "Diamonds", "Clubs", "Spades" };
    printf("%s of %s\n", ranks[card.rank - 2], suits[card.suit]);
}

void printHand(Player player) {
    printf("Player's Hand:\n");
    for (int i = 0; i < NUM_CARDS; i++) {
        printCard(player.hand[i]);
    }
}

int evaluateHand(Player player) {
    int rankCount[NUM_RANKS + 1] = {0};
    for (int i = 0; i < NUM_CARDS; i++) {
        rankCount[player.hand[i].rank]++;
    }
  
    // Check for pairs, three of a kind, etc.
    for (int i = 0; i <= NUM_RANKS; i++) {
        if (rankCount[i] == 4) return 7; // Four of a kind
        if (rankCount[i] == 3) return 4; // Three of a kind
        if (rankCount[i] == 2) return 1; // One pair
    }
    return 0; // No significant hand
}

void declareWinner(Player player1, Player player2) {
    int handValue1 = evaluateHand(player1);
    int handValue2 = evaluateHand(player2);
  
    if (handValue1 > handValue2) {
        printf("Player 1 wins!\n");
    } else if (handValue2 > handValue1) {
        printf("Player 2 wins!\n");
    } else {
        printf("It's a tie!\n");
    }
}

int main() {
    srand(time(0));

    Card deck[52];
    initializeDeck(deck);
    shuffleDeck(deck);

    Player player1, player2;
    dealCards(deck, &player1, &player2);
  
    printHand(player1);
    printHand(player2);
  
    declareWinner(player1, player2);
  
    return 0;
}