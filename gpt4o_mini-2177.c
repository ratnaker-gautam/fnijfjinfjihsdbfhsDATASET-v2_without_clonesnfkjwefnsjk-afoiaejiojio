//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CARDS_IN_DECK 52
#define HAND_SIZE 5

typedef enum {SPADES, HEARTS, DIAMONDS, CLUBS} Suit;
typedef enum {TWO = 2, THREE, FOUR, FIVE, SIX, SEVEN, EIGHT, NINE, TEN, JACK = 11, QUEEN, KING, ACE} Rank;

typedef struct {
    Rank rank;
    Suit suit;
} Card;

Card deck[CARDS_IN_DECK];
Card player1[HAND_SIZE];
Card player2[HAND_SIZE];

void initializeDeck() {
    int index = 0;
    for (int suit = SPADES; suit <= CLUBS; suit++) {
        for (int rank = TWO; rank <= ACE; rank++) {
            deck[index].rank = rank;
            deck[index].suit = suit;
            index++;
        }
    }
}

void shuffleDeck() {
    for (int i = 0; i < CARDS_IN_DECK; i++) {
        int r = rand() % CARDS_IN_DECK;
        Card temp = deck[i];
        deck[i] = deck[r];
        deck[r] = temp;
    }
}

void dealHands() {
    for (int i = 0; i < HAND_SIZE; i++) {
        player1[i] = deck[i];
        player2[i] = deck[i + HAND_SIZE];
    }
}

void printCard(Card card) {
    const char* suits[] = {"Spades", "Hearts", "Diamonds", "Clubs"};
    const char* ranks[] = {"", "2", "3", "4", "5", "6", "7", "8", "9", "10", "Jack", "Queen", "King", "Ace"};
    printf("%s of %s\n", ranks[card.rank], suits[card.suit]);
}

void printHand(Card hand[]) {
    printf("Hand:\n");
    for (int i = 0; i < HAND_SIZE; i++) {
        printCard(hand[i]);
    }
}

int compareHands() {
    // Simple comparison to determine the higher card between two players
    int player1High = 0;
    int player2High = 0;

    for (int i = 0; i < HAND_SIZE; i++) {
        if (player1[i].rank > player1High) {
            player1High = player1[i].rank;
        }
        if (player2[i].rank > player2High) {
            player2High = player2[i].rank;
        }
    }

    return player1High - player2High; // Positive if player1 wins, negative if player2 wins
}

void announceWinner(int result) {
    if (result > 0) {
        printf("Player 1 wins with the higher card!\n");
    } else if (result < 0) {
        printf("Player 2 wins with the higher card!\n");
    } else {
        printf("It's a tie! Both players have the same top card.\n");
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    printf("Welcome to Poker! Let's play a simplified version.\n\n");

    initializeDeck();
    shuffleDeck();
    dealHands();

    printf("Player 1's Hand:\n");
    printHand(player1);
    printf("\nPlayer 2's Hand:\n");
    printHand(player2);
    printf("\n");

    int result = compareHands();
    announceWinner(result);

    return 0;
}