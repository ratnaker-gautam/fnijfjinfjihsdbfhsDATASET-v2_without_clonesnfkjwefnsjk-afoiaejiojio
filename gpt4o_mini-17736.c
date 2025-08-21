//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DECK_SIZE 52
#define PLAYER_COUNT 2

typedef enum {
    HEARTS = 0, 
    DIAMONDS, 
    CLUBS, 
    SPADES
} Suit;

typedef struct {
    int rank;   // 1-13 (Ace to King)
    Suit suit;  // Suit of the card
} Card;

Card deck[DECK_SIZE];

void initializeDeck() {
    int index = 0;
    for (int suit = HEARTS; suit <= SPADES; ++suit) {
        for (int rank = 1; rank <= 13; ++rank) {
            deck[index].rank = rank;
            deck[index].suit = suit;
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

void drawCard(Card *card) {
    static int cardIndex = 0;
    if (cardIndex < DECK_SIZE) {
        *card = deck[cardIndex++];
    } else {
        printf("No more cards in the deck.\n");
    }
}

void displayCard(Card card) {
    const char *ranks[] = {"", "Ace", "2", "3", "4", "5", "6", "7", "8", "9", "10", "Jack", "Queen", "King"};
    const char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};

    printf("%s of %s\n", ranks[card.rank], suits[card.suit]);
}

int compareCards(Card card1, Card card2) {
    return card1.rank - card2.rank;
}

void playPoker() {
    Card playerCards[PLAYER_COUNT];
    
    for (int i = 0; i < PLAYER_COUNT; i++) {
        printf("Player %d's turn:\n", i + 1);
        drawCard(&playerCards[i]);
        displayCard(playerCards[i]);
    }

    int result = compareCards(playerCards[0], playerCards[1]);
    if (result > 0) {
        printf("Player 1 wins!\n");
    } else if (result < 0) {
        printf("Player 2 wins!\n");
    } else {
        printf("It's a tie!\n");
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    initializeDeck();  // Prepare the deck
    shuffleDeck();     // Shuffle the deck

    printf("Welcome to the Poker Game!\n");
    playPoker();       // Start the game

    return 0;
}