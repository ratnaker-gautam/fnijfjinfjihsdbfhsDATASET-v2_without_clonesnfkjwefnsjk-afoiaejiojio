//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_CARDS 52
#define HAND_SIZE 5
#define DECK_SIZE 12

// Card structure
typedef struct Card {
    char *suit;
    char *value;
} Card;

// Deck structure
typedef struct Deck {
    Card cards[MAX_CARDS];
    int top;
} Deck;

// Function prototypes
void initializeDeck(Deck *deck);
void shuffleDeck(Deck *deck);
void dealHand(Deck *deck, Card hand[]);
void printHand(Card hand[]);
void playPoker();

int main() {
    printf("WELCOME TO THE SHOCKING POKER GAME!\n");
    printf("Prepare yourself for the ultimate poker experience...\n");

    srand(time(0)); // Seed the random number generator
    playPoker(); // Start the game
    
    return 0;
}

void playPoker() {
    Deck deck;
    Card hand[HAND_SIZE];
    
    initializeDeck(&deck);
    shuffleDeck(&deck);
    dealHand(&deck, hand);
    
    printf("You have been dealt the following hand:\n");
    printHand(hand);
    
    // Simulate a simple decision for play
    printf("Do you dare to continue? (y/n): ");
    char choice;
    scanf(" %c", &choice);
    
    if (choice == 'y' || choice == 'Y') {
        printf("You chose to continue... The stakes are high!\n");
        // More game logic would go here
    } else {
        printf("You have chosen to fold. How disappointing!\n");
    }
}

void initializeDeck(Deck *deck) {
    const char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
    const char *values[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};
    
    int index = 0;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 13; j++) {
            deck->cards[index].suit = (char *)suits[i];
            deck->cards[index].value = (char *)values[j];
            index++;
        }
    }
    deck->top = MAX_CARDS - 1;
}

void shuffleDeck(Deck *deck) {
    for (int i = 0; i < MAX_CARDS; i++) {
        int r = rand() % MAX_CARDS;
        Card temp = deck->cards[i];
        deck->cards[i] = deck->cards[r];
        deck->cards[r] = temp;
    }
    printf("The deck has been shuffled. Get ready for surprises!\n");
}

void dealHand(Deck *deck, Card hand[]) {
    printf("Dealing cards...\n");
    for (int i = 0; i < HAND_SIZE; i++) {
        hand[i] = deck->cards[deck->top--];
    }
    printf("Cards dealt! Hold your breath...\n");
}

void printHand(Card hand[]) {
    for (int i = 0; i < HAND_SIZE; i++) {
        printf("Card %d: %s of %s\n", i + 1, hand[i].value, hand[i].suit);
    }
    
    printf("Your hand is complete! What WILL you do next?\n");
}