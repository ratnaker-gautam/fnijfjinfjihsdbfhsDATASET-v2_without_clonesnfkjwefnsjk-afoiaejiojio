//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_CARDS 52
#define HAND_SIZE 5

typedef struct {
    char *rank;
    char *suit;
} Card;

typedef struct {
    Card hand[HAND_SIZE];
    int handValue;
} Player;

const char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};
const char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};

Card deck[NUM_CARDS];
int deckIndex = 0;

void initializeDeck() {
    int i, j, index = 0;
    for (i = 0; i < 13; i++) {
        for (j = 0; j < 4; j++) {
            deck[index].rank = (char *)ranks[i];
            deck[index].suit = (char *)suits[j];
            index++;
        }
    }
}

void shuffleDeck() {
    srand(time(NULL));
    for (int i = 0; i < NUM_CARDS; i++) {
        int randomIndex = rand() % NUM_CARDS;
        Card temp = deck[i];
        deck[i] = deck[randomIndex];
        deck[randomIndex] = temp;
    }
}

void dealCards(Player *player) {
    for (int i = 0; i < HAND_SIZE; i++) {
        player->hand[i] = deck[deckIndex++];
    }
}

void printHand(Player *player) {
    for (int i = 0; i < HAND_SIZE; i++) {
        printf("%s of %s\n", player->hand[i].rank, player->hand[i].suit);
    }
}

int calculateHandValue(Player *player) {
    // Simple hand value calculation (just the highest rank for demonstration)
    int value = 0;
    for (int i = 0; i < HAND_SIZE; i++) {
        for (int j = 0; j < 13; j++) {
            if (strcmp(player->hand[i].rank, ranks[j]) == 0) {
                value = value > j ? value : j; // Store the highest value
            }
        }
    }
    return value;
}

void compareHands(Player *player1, Player *player2) {
    printf("Player 1's hand value: %d\n", player1->handValue);
    printf("Player 2's hand value: %d\n", player2->handValue);
    
    if (player1->handValue > player2->handValue) {
        printf("Player 1 wins!\n");
    } else if (player1->handValue < player2->handValue) {
        printf("Player 2 wins!\n");
    } else {
        printf("It's a tie!\n");
    }
}

int main() {
    Player player1, player2;

    initializeDeck();
    shuffleDeck();
    
    // Deal cards
    dealCards(&player1);
    dealCards(&player2);
    
    printf("Player 1's hand:\n");
    printHand(&player1);
    player1.handValue = calculateHandValue(&player1);
    
    printf("\nPlayer 2's hand:\n");
    printHand(&player2);
    player2.handValue = calculateHandValue(&player2);
    
    printf("\nComparing hands...\n");
    compareHands(&player1, &player2);
    
    return 0;
}