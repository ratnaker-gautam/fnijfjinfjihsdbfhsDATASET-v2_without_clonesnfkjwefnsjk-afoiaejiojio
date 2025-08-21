//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_CARDS 52
#define HAND_SIZE 5

const char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
const char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};

typedef struct {
    char *rank;
    char *suit;
} Card;

typedef struct {
    Card hand[HAND_SIZE];
    int handValue;
} Player;

Card deck[NUM_CARDS];
int topCard = 0;

void initializeDeck() {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 13; j++) {
            deck[i * 13 + j].suit = (char *)suits[i];
            deck[i * 13 + j].rank = (char *)ranks[j];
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

void dealCards(Player *player) {
    for (int i = 0; i < HAND_SIZE; i++) {
        player->hand[i] = deck[topCard++];
    }
}

void printHand(Player player) {
    for (int i = 0; i < HAND_SIZE; i++) {
        printf("%s of %s\n", player.hand[i].rank, player.hand[i].suit);
    }
}

int handValue(Player *player) {
    int value = 0;
    for (int i = 0; i < HAND_SIZE; i++) {
        if (player->hand[i].rank[0] >= '2' && player->hand[i].rank[0] <= '9') {
            value += player->hand[i].rank[0] - '0';
        } else if (strcmp(player->hand[i].rank, "10") == 0) {
            value += 10;
        } else {
            value += 10; // J, Q, K, A all counted as 10 for simplicity
        }
    }
    player->handValue = value;
    return value;
}

void determineWinner(Player player1, Player player2) {
    printf("\nPlayer 1's hand value: %d\n", player1.handValue);
    printf("Player 2's hand value: %d\n", player2.handValue);
    
    if (player1.handValue > player2.handValue) {
        printf("Player 1 wins!\n");
    } else if (player1.handValue < player2.handValue) {
        printf("Player 2 wins!\n");
    } else {
        printf("It's a tie!\n");
    }
}

int main() {
    Player player1, player2;

    initializeDeck();
    shuffleDeck();
    dealCards(&player1);
    dealCards(&player2);

    printf("Player 1's hand:\n");
    printHand(player1);
    handValue(&player1);
    
    printf("\nPlayer 2's hand:\n");
    printHand(player2);
    handValue(&player2);

    determineWinner(player1, player2);

    return 0;
}