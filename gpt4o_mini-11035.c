//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define DECK_SIZE 52
#define HAND_SIZE 2
#define COMMUNITY_SIZE 5

const char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
const char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};

typedef struct {
    char rank[3];
    char suit[10];
} Card;

typedef struct {
    Card hand[HAND_SIZE];
    int handValue; // Simplified hand value for comparison
} Player;

Card deck[DECK_SIZE];
Player player, dealer;

void initializeDeck() {
    int index = 0;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 13; j++) {
            strcpy(deck[index].rank, ranks[j]);
            strcpy(deck[index].suit, suits[i]);
            index++;
        }
    }
}

void shuffleDeck() {
    for (int i = DECK_SIZE - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void dealHands() {
    for (int i = 0; i < HAND_SIZE; i++) {
        player.hand[i] = deck[i * 2];
        dealer.hand[i] = deck[i * 2 + 1];
    }
}

void dealCommunityCards(Card communityCards[]) {
    for (int i = 0; i < COMMUNITY_SIZE; i++) {
        communityCards[i] = deck[HAND_SIZE * 2 + i];
    }
}

void printCard(Card card) {
    printf("%s of %s\n", card.rank, card.suit);
}

void printHand(Player player) {
    printf("Hand:\n");
    for (int i = 0; i < HAND_SIZE; i++) {
        printCard(player.hand[i]);
    }
}

void printCommunityCards(Card communityCards[]) {
    printf("Community Cards:\n");
    for (int i = 0; i < COMMUNITY_SIZE; i++) {
        printCard(communityCards[i]);
    }
}

int evaluateHand(Player player, Card communityCards[]) {
    // Simplified hand evaluation based on highest card
    int highestValue = 0;
    for (int i = 0; i < HAND_SIZE; i++) {
        for (int j = 0; j < 13; j++) {
            if (strcmp(player.hand[i].rank, ranks[j]) == 0) {
                if (j > highestValue) highestValue = j;
            }
        }
    }
    for (int i = 0; i < COMMUNITY_SIZE; i++) {
        for (int j = 0; j < 13; j++) {
            if (strcmp(communityCards[i].rank, ranks[j]) == 0) {
                if (j > highestValue) highestValue = j;
            }
        }
    }
    return highestValue;
}

void determineWinner(int playerValue, int dealerValue) {
    if (playerValue > dealerValue) {
        printf("You win!\n");
    } else if (dealerValue > playerValue) {
        printf("Dealer wins!\n");
    } else {
        printf("It's a tie!\n");
    }
}

int main() {
    srand(time(NULL));
    initializeDeck();
    shuffleDeck();

    Card communityCards[COMMUNITY_SIZE];

    dealHands();
    dealCommunityCards(communityCards);

    printf("Your Cards:\n");
    printHand(player);
    printf("\nDealer's Cards:\n");
    printHand(dealer);
    printf("\n");

    printCommunityCards(communityCards);
    printf("\n");

    player.handValue = evaluateHand(player, communityCards);
    dealer.handValue = evaluateHand(dealer, communityCards);

    determineWinner(player.handValue, dealer.handValue);

    return 0;
}