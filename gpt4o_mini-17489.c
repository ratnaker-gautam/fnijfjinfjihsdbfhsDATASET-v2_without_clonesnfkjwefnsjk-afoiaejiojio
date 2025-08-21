//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DECK_SIZE 52
#define HAND_SIZE 5

// Card structure
typedef struct {
    int value; // 2-14 (2-10, J=11, Q=12, K=13, A=14)
    char suit; // 'H', 'D', 'C', 'S'
} Card;

// Function to generate a deck of cards
void generateDeck(Card deck[]) {
    char suits[] = {'H', 'D', 'C', 'S'};
    int index = 0;
    for(int i = 0; i < 4; i++) {
        for(int j = 2; j <= 14; j++) {
            deck[index].value = j;
            deck[index].suit = suits[i];
            index++;
        }
    }
}

// Function to shuffle the deck
void shuffleDeck(Card deck[]) {
    for(int i = 0; i < DECK_SIZE; i++) {
        int randomIndex = rand() % DECK_SIZE;
        Card temp = deck[i];
        deck[i] = deck[randomIndex];
        deck[randomIndex] = temp;
    }
}

// Function to print a hand of cards
void printHand(Card hand[]) {
    for(int i = 0; i < HAND_SIZE; i++) {
        printf("%d%c ", hand[i].value, hand[i].suit);
    }
    printf("\n");
}

// Function to check for a Royal Flush
int isRoyalFlush(Card hand[]) {
    int hasAce = 0, hasKing = 0, hasQueen = 0, hasJack = 0, hasTen = 0;
    char suit = hand[0].suit;

    for(int i = 0; i < HAND_SIZE; i++) {
        if(hand[i].suit != suit) {
            return 0; // not all same suit
        }
        
        if(hand[i].value == 14) hasAce = 1;
        if(hand[i].value == 13) hasKing = 1;
        if(hand[i].value == 12) hasQueen = 1;
        if(hand[i].value == 11) hasJack = 1;
        if(hand[i].value == 10) hasTen = 1;
    }

    return hasAce && hasKing && hasQueen && hasJack && hasTen;
}

// Function to evaluate the hand
void evaluateHand(Card hand[]) {
    if(isRoyalFlush(hand)) {
        printf("Royal Flush!\n");
    } else {
        printf("No Royal Flush.\n");
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    Card deck[DECK_SIZE];
    Card hand[HAND_SIZE];

    generateDeck(deck);
    shuffleDeck(deck);

    // Deal a hand
    for(int i = 0; i < HAND_SIZE; i++) {
        hand[i] = deck[i];
    }

    printf("Your hand: ");
    printHand(hand);
    evaluateHand(hand);

    return 0;
}