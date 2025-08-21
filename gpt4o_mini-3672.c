//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_CARDS 52
#define NUM_PLAYERS 2
#define HAND_SIZE 5

typedef enum {
    HEARTS, DIAMONDS, CLUBS, SPADES
} Suit;

typedef struct {
    int value; // 1-13 for A-13
    Suit suit;
} Card;

typedef struct {
    Card hand[HAND_SIZE];
    int numCards;
} Player;

void initializeDeck(Card *deck) {
    int index = 0;
    for (int suit = HEARTS; suit <= SPADES; suit++) {
        for (int value = 1; value <= 13; value++) {
            deck[index].value = value;
            deck[index].suit = suit;
            index++;
        }
    }
}

void shuffleDeck(Card *deck) {
    for (int i = 0; i < MAX_CARDS; i++) {
        int j = rand() % MAX_CARDS;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void dealCards(Card *deck, Player *players) {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        players[i].numCards = HAND_SIZE;
        for (int j = 0; j < HAND_SIZE; j++) {
            players[i].hand[j] = deck[(i * HAND_SIZE) + j];
        }
    }
}

void printCard(Card card) {
    const char *values[] = {"A", "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K"};
    const char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
    printf("%s of %s\n", values[card.value - 1], suits[card.suit]);
}

void printPlayerHand(Player player) {
    printf("Player's hand:\n");
    for (int i = 0; i < player.numCards; i++) {
        printCard(player.hand[i]);
    }
}

int main() {
    srand(time(0));
    Card deck[MAX_CARDS];
    Player players[NUM_PLAYERS];

    initializeDeck(deck);
    shuffleDeck(deck);
    dealCards(deck, players);

    printPlayerHand(players[0]);  // Player
    printf("Dealer's face-up card:\n");
    printCard(players[1].hand[0]); // Dealer

    printf("Press any key to reveal the dealer's hand...\n");
    getchar();

    printPlayerHand(players[1]);  // Dealer

    // Simple Decision Making
    int playerScore = 0; // You can implement more complex scoring later
    for (int i = 0; i < HAND_SIZE; i++) {
        playerScore += players[0].hand[i].value;
    }

    int dealerScore = 0; // Simple scoring for the dealer
    for (int i = 0; i < HAND_SIZE; i++) {
        dealerScore += players[1].hand[i].value;
    }

    printf("Final Scores: Player: %d, Dealer: %d\n", playerScore, dealerScore);
    if (playerScore > dealerScore) {
        printf("You win!\n");
    } else if (playerScore < dealerScore) {
        printf("Dealer wins!\n");
    } else {
        printf("It's a draw!\n");
    }

    return 0;
}