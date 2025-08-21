//Falcon-180B DATASET v1.0 Category: Poker Game ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DECK_SIZE 52
#define NUM_PLAYERS 2
#define NUM_CARDS_DEALT 5

typedef struct {
    char rank;
    char suit;
    int value;
} Card;

void shuffleDeck(Card deck[]);
void dealCards(Card deck[], Card hand[], int n);
int evaluateHand(Card hand[], int n);

int main() {
    Card deck[DECK_SIZE];
    Card player1Hand[NUM_CARDS_DEALT];
    Card player2Hand[NUM_CARDS_DEALT];
    int player1Score, player2Score;

    // Initialize deck
    for (int i = 0; i < DECK_SIZE; i++) {
        deck[i].rank = 'A' + i % 13;
        deck[i].suit = 'S' + i / 13;
        deck[i].value = i % 13 + 1;
    }

    srand(time(NULL));
    shuffleDeck(deck);

    dealCards(deck, player1Hand, NUM_CARDS_DEALT);
    player1Score = evaluateHand(player1Hand, NUM_CARDS_DEALT);

    dealCards(deck, player2Hand, NUM_CARDS_DEALT);
    player2Score = evaluateHand(player2Hand, NUM_CARDS_DEALT);

    printf("Player 1 hand: ");
    for (int i = 0; i < NUM_CARDS_DEALT; i++) {
        printf("%c%c ", player1Hand[i].rank, player1Hand[i].suit);
    }
    printf("\nScore: %d\n", player1Score);

    printf("Player 2 hand: ");
    for (int i = 0; i < NUM_CARDS_DEALT; i++) {
        printf("%c%c ", player2Hand[i].rank, player2Hand[i].suit);
    }
    printf("\nScore: %d\n", player2Score);

    if (player1Score > player2Score) {
        printf("Player 1 wins!\n");
    } else if (player2Score > player1Score) {
        printf("Player 2 wins!\n");
    } else {
        printf("It's a tie!\n");
    }

    return 0;
}

void shuffleDeck(Card deck[]) {
    for (int i = 0; i < DECK_SIZE; i++) {
        int j = rand() % DECK_SIZE;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void dealCards(Card deck[], Card hand[], int n) {
    for (int i = 0; i < n; i++) {
        hand[i] = deck[i];
    }
}

int evaluateHand(Card hand[], int n) {
    int score = 0;
    int numAces = 0;

    for (int i = 0; i < n; i++) {
        if (hand[i].rank == 'A') {
            numAces++;
        } else if (hand[i].rank == 'K' || hand[i].rank == 'Q' || hand[i].rank == 'J') {
            score += 10;
        } else {
            score += hand[i].value;
        }
    }

    while (numAces > 0 && score <= 21) {
        score += 10;
        numAces--;
    }

    return score;
}