//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_CARDS 52
#define HAND_SIZE 5

typedef struct {
    char *suit;
    char *rank;
} Card;

const char *suits[4] = {"Hearts", "Diamonds", "Clubs", "Spades"};
const char *ranks[13] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};

Card deck[NUM_CARDS];
Card playerHand[HAND_SIZE];

void initializeDeck() {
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
    for (int i = NUM_CARDS - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void dealHand() {
    for (int i = 0; i < HAND_SIZE; i++) {
        playerHand[i] = deck[i];
    }
}

void printHand() {
    printf("Your Hand:\n");
    for (int i = 0; i < HAND_SIZE; i++) {
        printf("%s of %s\n", playerHand[i].rank, playerHand[i].suit);
    }
}

const char* evaluateHand() {
    // Just a simple evaluation for this example
    // In a real poker game, you'd want a proper evaluation
    int rankCount[13] = {0};
    for (int i = 0; i < HAND_SIZE; i++) {
        for (int j = 0; j < 13; j++) {
            if (strcmp(playerHand[i].rank, ranks[j]) == 0) {
                rankCount[j]++;
            }
        }
    }

    int pairs = 0, threeOfAKind = 0, fourOfAKind = 0;

    for (int i = 0; i < 13; i++) {
        if (rankCount[i] == 2) pairs++;
        else if (rankCount[i] == 3) threeOfAKind++;
        else if (rankCount[i] == 4) fourOfAKind++;
    }

    if (fourOfAKind > 0) return "Four of a Kind!";
    if (threeOfAKind > 0 && pairs > 0) return "Full House!";
    if (threeOfAKind > 0) return "Three of a Kind!";
    if (pairs == 2) return "Two Pairs!";
    if (pairs == 1) return "One Pair!";
    return "High Card!";
}

int main() {
    printf("Welcome to the Cheerful Poker Game!\n");
    printf("Let's have some fun! 🎉\n");

    initializeDeck();
    shuffleDeck();
    dealHand();
    printHand();

    const char *result = evaluateHand();
    printf("Hand Evaluation: %s\n", result);

    printf("Thanks for playing! Come back soon! 😊\n");
    return 0;
}