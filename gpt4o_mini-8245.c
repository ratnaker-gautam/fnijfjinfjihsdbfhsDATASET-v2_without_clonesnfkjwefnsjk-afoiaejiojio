//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define HAND_SIZE 5
#define DECK_SIZE 52
#define SUITS 4
#define RANKS 13

typedef struct {
    char *suit;
    char *rank;
} Card;

const char *suits[SUITS] = {"Hearts", "Diamonds", "Clubs", "Spades"};
const char *ranks[RANKS] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "Jack", "Queen", "King", "Ace"};

Card deck[DECK_SIZE];
Card playerHand[HAND_SIZE];
Card dealerHand[HAND_SIZE];

void initDeck() {
    int k = 0;
    for (int i = 0; i < SUITS; i++) {
        for (int j = 0; j < RANKS; j++) {
            deck[k].suit = (char *)suits[i];
            deck[k].rank = (char *)ranks[j];
            k++;
        }
    }
}

void shuffleDeck() {
    srand(time(0));
    for (int i = 0; i < DECK_SIZE; i++) {
        int r = i + rand() % (DECK_SIZE - i);
        Card temp = deck[i];
        deck[i] = deck[r];
        deck[r] = temp;
    }
}

void dealHands() {
    for (int i = 0; i < HAND_SIZE; i++) {
        playerHand[i] = deck[i];
        dealerHand[i] = deck[HAND_SIZE + i];
    }
}

void printHand(Card hand[]) {
    for (int i = 0; i < HAND_SIZE; i++) {
        printf("%s of %s\n", hand[i].rank, hand[i].suit);
    }
}

int evaluateHand(Card hand[]) {
    int rankCount[RANKS] = {0};
    int suitCount[SUITS] = {0};
    int isFlush = 1;
    
    for (int i = 0; i < HAND_SIZE; i++) {
        int rankIndex = (int)(hand[i].rank - ranks[0]);
        rankCount[rankIndex]++;
        int suitIndex = (int)(hand[i].suit - suits[0]);
        suitCount[suitIndex]++;
        
        if (suitCount[0] != HAND_SIZE && suitCount[1] != HAND_SIZE &&
            suitCount[2] != HAND_SIZE && suitCount[3] != HAND_SIZE) {
                isFlush = 0;
        }
    }

    int isStraight = 1;
    for (int i = 0; i < RANKS - 1; i++) {
        if (rankCount[i] > 0 && rankCount[i + 1] == 0) {
            isStraight = 0;
            break;
        }
    }

    if (isFlush && isStraight) return 8; // Straight flush
    if (isFlush) return 5; // Flush
    if (isStraight) return 4; // Straight
    
    for (int i = 0; i < RANKS; i++) {
        if (rankCount[i] == 4) return 7; // Four of a kind
        if (rankCount[i] == 3) {
            for (int j = 0; j < RANKS; j++) {
                if (rankCount[j] == 2) return 6; // Full house
            }
            return 3; // Three of a kind
        }
        if (rankCount[i] == 2) {
            for (int j = 0; j < RANKS; j++) {
                if (rankCount[j] == 2) return 2; // Two pairs
            }
            return 1; // One pair
        }
    }
    
    return 0; // High card
}

void playPoker() {
    initDeck();
    shuffleDeck();
    dealHands();

    printf("Player's Hand:\n");
    printHand(playerHand);
    printf("Dealer's Hand:\n");
    printHand(dealerHand);

    int playerScore = evaluateHand(playerHand);
    int dealerScore = evaluateHand(dealerHand);

    printf("\nPlayer's Score: %d\n", playerScore);
    printf("Dealer's Score: %d\n", dealerScore);
    
    if (playerScore > dealerScore) {
        printf("Player wins!\n");
    } else if (dealerScore > playerScore) {
        printf("Dealer wins!\n");
    } else {
        printf("It's a tie!\n");
    }
}

int main() {
    playPoker();
    return 0;
}