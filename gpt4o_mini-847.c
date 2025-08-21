//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARDS 52
#define HAND_SIZE 5

typedef struct {
    char *suit;
    char *rank;
} Card;

typedef struct {
    Card hand[HAND_SIZE];
    int handSize;
} Player;

const char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
const char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};

Card deck[NUM_CARDS];
int topCardIndex = 0;

// Function to initialize the deck
void initializeDeck() {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 13; j++) {
            deck[i * 13 + j].suit = (char *)suits[i];
            deck[i * 13 + j].rank = (char *)ranks[j];
        }
    }
}

// Function to shuffle the deck
void shuffleDeck() {
    srand(time(NULL));
    for (int i = 0; i < NUM_CARDS; i++) {
        int j = rand() % NUM_CARDS;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

// Function to deal a card from the deck
Card dealCard() {
    if (topCardIndex >= NUM_CARDS) {
        printf("No more cards in the deck!\n");
        exit(1);
    }
    return deck[topCardIndex++];
}

// Function to display a player's hand
void displayHand(Player *player) {
    for (int i = 0; i < player->handSize; i++) {
        printf("%s of %s\n", player->hand[i].rank, player->hand[i].suit);
    }
}

// Function to play the game
void playPoker() {
    Player player;
    player.handSize = HAND_SIZE;

    printf("Welcome to the Poker Game!\n");
    printf("Shuffling the deck...\n");
    shuffleDeck();
    
    printf("Dealing your hand...\n");
    for (int i = 0; i < HAND_SIZE; i++) {
        player.hand[i] = dealCard();
    }

    printf("Your hand:\n");
    displayHand(&player);
}

// Main function
int main() {
    initializeDeck();

    printf("---------- POKER GAME ----------\n");
    playPoker();
    
    printf("Thank you for playing!\n");
    return 0;
}