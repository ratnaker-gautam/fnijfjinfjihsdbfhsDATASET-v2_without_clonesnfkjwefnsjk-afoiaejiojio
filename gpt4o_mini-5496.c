//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_CARDS 52
#define HAND_SIZE 5

typedef enum {SPADES, HEARTS, DIAMONDS, CLUBS} Suit;
typedef enum {TWO, THREE, FOUR, FIVE, SIX, SEVEN, EIGHT, NINE, TEN, JACK, QUEEN, KING, ACE} Rank;

typedef struct {
    Suit suit;
    Rank rank;
} Card;

typedef struct {
    Card hand[HAND_SIZE];
} Player;

void createDeck(Card *deck) {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 13; j++) {
            deck[i * 13 + j].suit = i;
            deck[i * 13 + j].rank = j;
        }
    }
}

void shuffleDeck(Card *deck) {
    for (int i = 0; i < MAX_CARDS; i++) {
        int randIndex = rand() % MAX_CARDS;
        Card temp = deck[i];
        deck[i] = deck[randIndex];
        deck[randIndex] = temp;
    }
}

void dealCards(Card *deck, Player *player1, Player *player2) {
    for (int i = 0; i < HAND_SIZE; i++) {
        player1->hand[i] = deck[i];
        player2->hand[i] = deck[i + HAND_SIZE];
    }
}

void printCard(Card card) {
    const char *rankNames[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};
    const char *suitNames[] = {"Spades", "Hearts", "Diamonds", "Clubs"};
    printf("%s of %s\n", rankNames[card.rank], suitNames[card.suit]);
}

void printHand(Player player) {
    for (int i = 0; i < HAND_SIZE; i++) {
        printCard(player.hand[i]);
    }
}

int evaluateHand(Player player) {
    // For simplicity, this function just returns the highest card's rank
    // Real poker evaluation would be more complex (pair, flush, etc.)
    int highestRank = -1;
    for (int i = 0; i < HAND_SIZE; i++) {
        if (player.hand[i].rank > highestRank) {
            highestRank = player.hand[i].rank;
        }
    }
    return highestRank;
}

void declareWinner(Player player1, Player player2) {
    int player1Score = evaluateHand(player1);
    int player2Score = evaluateHand(player2);

    printf("Player 1's highest card: %d\n", player1Score);
    printf("Player 2's highest card: %d\n", player2Score);

    if (player1Score > player2Score) {
        printf("Player 1 wins!\n");
    } else if (player1Score < player2Score) {
        printf("Player 2 wins!\n");
    } else {
        printf("It's a draw!\n");
    }
}

int main() {
    srand(time(NULL));
    Card deck[MAX_CARDS];

    // Create and shuffle deck
    createDeck(deck);
    shuffleDeck(deck);

    // Create players
    Player player1, player2;

    // Deal cards
    dealCards(deck, &player1, &player2);

    // Display hands
    printf("Player 1's hand:\n");
    printHand(player1);
    printf("\nPlayer 2's hand:\n");
    printHand(player2);
    printf("\n");

    // Declare the winner
    declareWinner(player1, player2);

    return 0;
}