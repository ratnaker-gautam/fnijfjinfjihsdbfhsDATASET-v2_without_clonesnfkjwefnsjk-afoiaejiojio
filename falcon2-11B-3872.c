//Falcon2-11B DATASET v1.0 Category: Poker Game ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARDS 52
#define PLAYER_HAND_SIZE 5
#define DEALER_HAND_SIZE 2

#define NUM_PLAYERS 2

// Define the deck of cards
typedef struct {
    char suit[2];
    char rank[2];
} Card;

Card deck[NUM_CARDS];

// Initialize the deck
void initDeck() {
    for (int i = 0; i < NUM_CARDS; i++) {
        int rank = rand() % 4; // 0 = 2, 1 = 3, 2 = 4, 3 = 5
        int suit = rand() % 4; // 0 = spades, 1 = clubs, 2 = hearts, 3 = diamonds

        switch (rank) {
            case 0:
                deck[i].suit[0] ='s';
                deck[i].suit[1] = 'p';
                deck[i].rank[0] = '2';
                deck[i].rank[1] = '\0';
                break;
            case 1:
                deck[i].suit[0] ='s';
                deck[i].suit[1] = 'p';
                deck[i].rank[0] = '3';
                deck[i].rank[1] = '\0';
                break;
            case 2:
                deck[i].suit[0] ='s';
                deck[i].suit[1] = 'p';
                deck[i].rank[0] = '4';
                deck[i].rank[1] = '\0';
                break;
            case 3:
                deck[i].suit[0] ='s';
                deck[i].suit[1] = 'p';
                deck[i].rank[0] = '5';
                deck[i].rank[1] = '\0';
                break;
            case 4:
                deck[i].suit[0] = 'c';
                deck[i].suit[1] = 'l';
                deck[i].rank[0] = '2';
                deck[i].rank[1] = '\0';
                break;
            case 5:
                deck[i].suit[0] = 'c';
                deck[i].suit[1] = 'l';
                deck[i].rank[0] = '3';
                deck[i].rank[1] = '\0';
                break;
            case 6:
                deck[i].suit[0] = 'c';
                deck[i].suit[1] = 'l';
                deck[i].rank[0] = '4';
                deck[i].rank[1] = '\0';
                break;
            case 7:
                deck[i].suit[0] = 'c';
                deck[i].suit[1] = 'l';
                deck[i].rank[0] = '5';
                deck[i].rank[1] = '\0';
                break;
            case 8:
                deck[i].suit[0] = 'h';
                deck[i].suit[1] = 'e';
                deck[i].rank[0] = '2';
                deck[i].rank[1] = '\0';
                break;
            case 9:
                deck[i].suit[0] = 'h';
                deck[i].suit[1] = 'e';
                deck[i].rank[0] = '3';
                deck[i].rank[1] = '\0';
                break;
            case 10:
                deck[i].suit[0] = 'h';
                deck[i].suit[1] = 'e';
                deck[i].rank[0] = '4';
                deck[i].rank[1] = '\0';
                break;
            case 11:
                deck[i].suit[0] = 'h';
                deck[i].suit[1] = 'e';
                deck[i].rank[0] = '5';
                deck[i].rank[1] = '\0';
                break;
            case 12:
                deck[i].suit[0] = 'd';
                deck[i].suit[1] = 'i';
                deck[i].rank[0] = '2';
                deck[i].rank[1] = '\0';
                break;
            case 13:
                deck[i].suit[0] = 'd';
                deck[i].suit[1] = 'i';
                deck[i].rank[0] = '3';
                deck[i].rank[1] = '\0';
                break;
            case 14:
                deck[i].suit[0] = 'd';
                deck[i].suit[1] = 'i';
                deck[i].rank[0] = '4';
                deck[i].rank[1] = '\0';
                break;
            case 15:
                deck[i].suit[0] = 'd';
                deck[i].suit[1] = 'i';
                deck[i].rank[0] = '5';
                deck[i].rank[1] = '\0';
                break;
        }
    }
}

// Shuffle the deck
void shuffleDeck() {
    for (int i = NUM_CARDS - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

// Deal a card from the deck
Card dealCard() {
    return deck[rand() % NUM_CARDS];
}

// Deal the cards to the players
void dealCards(Card* hand, int size) {
    for (int i = 0; i < size; i++) {
        hand[i] = dealCard();
    }
}

// Print the cards in a hand
void printHand(Card* hand, int size) {
    for (int i = 0; i < size; i++) {
        printf("%c%c ", hand[i].suit[0], hand[i].suit[1]);
        printf("%c%c ", hand[i].rank[0], hand[i].rank[1]);
        printf("\n");
    }
}

// Print the hand and compare it to a given hand
void compareHands(Card* hand, Card* givenHand) {
    int score = 0;
    for (int i = 0; i < PLAYER_HAND_SIZE; i++) {
        if (hand[i].rank[0] == givenHand[i].rank[0] && hand[i].rank[1] == givenHand[i].rank[1]) {
            score++;
        }
    }
    printf("Your hand: ");
    printHand(hand, PLAYER_HAND_SIZE);
    printf("Dealer's hand: ");
    printHand(givenHand, DEALER_HAND_SIZE);
    printf("Score: %d\n", score);
}

int main() {
    initDeck();
    shuffleDeck();
    Card playerHand[PLAYER_HAND_SIZE];
    Card dealerHand[DEALER_HAND_SIZE];
    dealCards(playerHand, PLAYER_HAND_SIZE);
    dealCards(dealerHand, DEALER_HAND_SIZE);
    compareHands(playerHand, dealerHand);
    return 0;
}