//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARDS 52
#define HAND_SIZE 2

typedef struct {
    char *suit;
    char *rank;
} Card;

Card deck[NUM_CARDS];
Card player1[HAND_SIZE];
Card player2[HAND_SIZE];

void initializeDeck() {
    const char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
    const char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "Jack", "Queen", "King", "Ace"};
    
    int index = 0;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 13; j++) {
            deck[index].suit = (char *)suits[i];
            deck[index].rank = (char *)ranks[j];
            index++;
        }
    }
}

void shuffleDeck() {
    srand(time(NULL));
    for (int i = 0; i < NUM_CARDS; i++) {
        int j = rand() % NUM_CARDS;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void dealCards() {
    for (int i = 0; i < HAND_SIZE; i++) {
        player1[i] = deck[i * 2];
        player2[i] = deck[i * 2 + 1];
    }
}

void printHand(Card hand[]) {
    for (int i = 0; i < HAND_SIZE; i++) {
        printf("%s of %s\n", hand[i].rank, hand[i].suit);
    }
}

int compareHands() {
    int player1Value = 0;
    int player2Value = 0;

    for (int i = 0; i < HAND_SIZE; i++) {
        // Calculate value based on card rank for player 1
        if (player1[i].rank[0] >= '2' && player1[i].rank[0] <= '9') {
            player1Value += player1[i].rank[0] - '0';
        } else if (player1[i].rank[0] == '1' || player1[i].rank[0] == 'J') {
            player1Value += 10;
        } else if (player1[i].rank[0] == 'Q') {
            player1Value += 11;
        } else if (player1[i].rank[0] == 'K') {
            player1Value += 12;
        } else if (player1[i].rank[0] == 'A') {
            player1Value += 13;
        }

        // Calculate value based on card rank for player 2
        if (player2[i].rank[0] >= '2' && player2[i].rank[0] <= '9') {
            player2Value += player2[i].rank[0] - '0';
        } else if (player2[i].rank[0] == '1' || player2[i].rank[0] == 'J') {
            player2Value += 10;
        } else if (player2[i].rank[0] == 'Q') {
            player2Value += 11;
        } else if (player2[i].rank[0] == 'K') {
            player2Value += 12;
        } else if (player2[i].rank[0] == 'A') {
            player2Value += 13;
        }
    }

    return (player1Value > player2Value) ? 1 : (player1Value < player2Value ? -1 : 0);
}

int main() {
    initializeDeck();
    shuffleDeck();
    dealCards();

    printf("Player 1's Hand:\n");
    printHand(player1);
    printf("\nPlayer 2's Hand:\n");
    printHand(player2);

    int result = compareHands();
    if (result == 1) {
        printf("\nPlayer 1 wins!\n");
    } else if (result == -1) {
        printf("\nPlayer 2 wins!\n");
    } else {
        printf("\nIt's a tie!\n");
    }

    return 0;
}