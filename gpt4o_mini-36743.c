//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DECK_SIZE 52
#define HAND_SIZE 2

typedef struct {
    char *rank;
    char *suit;
} Card;

Card deck[DECK_SIZE];

void initializeDeck() {
    char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};
    char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
    int index = 0;

    for (int i = 0; i < 13; i++) {
        for (int j = 0; j < 4; j++) {
            deck[index].rank = ranks[i];
            deck[index].suit = suits[j];
            index++;
        }
    }
}

void shuffleDeck() {
    for (int i = 0; i < DECK_SIZE; i++) {
        int j = rand() % DECK_SIZE;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void dealHand(Card *hand) {
    for (int i = 0; i < HAND_SIZE; i++) {
        hand[i] = deck[i];
    }
}

int cardValue(Card card) {
    if (card.rank[0] >= '2' && card.rank[0] <= '9') {
        return card.rank[0] - '0'; // for '2' to '9'
    } else if (card.rank[0] == 'T') {
        return 10; // '10'
    } else if (card.rank[0] == 'J') {
        return 11; // 'J'
    } else if (card.rank[0] == 'Q') {
        return 12; // 'Q'
    } else if (card.rank[0] == 'K') {
        return 13; // 'K'
    } else if (card.rank[0] == 'A') {
        return 14; // 'A'
    }
    return 0; // Undefined case
}

void displayHand(Card *hand, int player) {
    printf("Player %d's hand:\n", player);
    for (int i = 0; i < HAND_SIZE; i++) {
        printf("%s of %s\n", hand[i].rank, hand[i].suit);
    }
}

int main() {
    srand(time(NULL));
    Card player1Hand[HAND_SIZE];
    Card player2Hand[HAND_SIZE];

    initializeDeck();
    shuffleDeck();

    dealHand(player1Hand);
    dealHand(player2Hand);

    displayHand(player1Hand, 1);
    displayHand(player2Hand, 2);

    int player1Value = cardValue(player1Hand[0]) + cardValue(player1Hand[1]);
    int player2Value = cardValue(player2Hand[0]) + cardValue(player2Hand[1]);

    printf("Player 1 total value: %d\n", player1Value);
    printf("Player 2 total value: %d\n", player2Value);

    if (player1Value > player2Value) {
        printf("Player 1 wins!\n");
    } else if (player2Value > player1Value) {
        printf("Player 2 wins!\n");
    } else {
        printf("It's a tie!\n");
    }

    return 0;
}