//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define CARDS_IN_DECK 52
#define HAND_SIZE 5
#define SUITS 4
#define RANKS 13

const char *suitNames[SUITS] = {"Hearts", "Diamonds", "Clubs", "Spades"};
const char *rankNames[RANKS] = {"Two", "Three", "Four", "Five", "Six", "Seven", "Eight", "Nine", "Ten", "Jack", "Queen", "King", "Ace"};

typedef struct {
    int rank;
    int suit;
} Card;

Card deck[CARDS_IN_DECK];
Card playerHand[HAND_SIZE];

void initializeDeck() {
    int index = 0;
    for (int suit = 0; suit < SUITS; suit++) {
        for (int rank = 0; rank < RANKS; rank++) {
            deck[index].suit = suit;
            deck[index].rank = rank;
            index++;
        }
    }
}

void shuffleDeck() {
    for (int i = 0; i < CARDS_IN_DECK; i++) {
        int r = rand() % CARDS_IN_DECK;
        Card temp = deck[i];
        deck[i] = deck[r];
        deck[r] = temp;
    }
}

void dealHand() {
    for (int i = 0; i < HAND_SIZE; i++) {
        playerHand[i] = deck[i];
    }
}

void printHand() {
    printf("Your hand:\n");
    for (int i = 0; i < HAND_SIZE; i++) {
        printf("%s of %s\n", rankNames[playerHand[i].rank], suitNames[playerHand[i].suit]);
    }
}

int calculateHandValue() {
    int value = 0;
    for (int i = 0; i < HAND_SIZE; i++) {
        value += (playerHand[i].rank + 2); // Value from 2(Ace) to 14
    }
    return value;
}

void playGame() {
    printf("Welcome to Minimalist Poker!\n");
    initializeDeck();
    shuffleDeck();
    dealHand();
    printHand();
    int handValue = calculateHandValue();
    printf("Your hand value is: %d\n", handValue);

    char choice;
    do {
        printf("Do you want to play again? (y/n): ");
        scanf(" %c", &choice);
    } while (choice != 'y' && choice != 'n');

    if (choice == 'y') {
        playGame(); // Restart the game
    } else {
        printf("Thanks for playing!\n");
    }
}

int main() {
    srand(time(NULL));
    playGame();
    return 0;
}