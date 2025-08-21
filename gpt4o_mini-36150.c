//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARDS 52
#define NUM_HANDS 2
#define CARDS_IN_HAND 5

const char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
const char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};

typedef struct {
    int rank; // 0 to 12
    int suit; // 0 to 3
} Card;

typedef struct {
    Card hand[CARDS_IN_HAND];
} Player;

Card deck[NUM_CARDS];
Player players[NUM_HANDS];

void initializeDeck() {
    int index = 0;
    for (int suit = 0; suit < 4; suit++) {
        for (int rank = 0; rank < 13; rank++) {
            deck[index].rank = rank;
            deck[index].suit = suit;
            index++;
        }
    }
}

void shuffleDeck() {
    for (int i = 0; i < NUM_CARDS; i++) {
        int randomIndex = rand() % NUM_CARDS;
        Card temp = deck[i];
        deck[i] = deck[randomIndex];
        deck[randomIndex] = temp;
    }
}

void dealCards() {
    for (int i = 0; i < NUM_HANDS; i++) {
        for (int j = 0; j < CARDS_IN_HAND; j++) {
            players[i].hand[j] = deck[i * CARDS_IN_HAND + j];
        }
    }
}

void printCard(Card card) {
    printf("%s of %s\n", ranks[card.rank], suits[card.suit]);
}

void printPlayerHand(Player player) {
    printf("Player's Hand:\n");
    for (int i = 0; i < CARDS_IN_HAND; i++) {
        printCard(player.hand[i]);
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    printf("Welcome to the thrilling C Poker Game!\n\n");

    initializeDeck();
    shuffleDeck();
    dealCards();

    for (int i = 0; i < NUM_HANDS; i++) {
        printPlayerHand(players[i]);
        printf("\n");
    }

    printf("Let's see who has the winning hand!\n");
    // For now, let's randomly decide a winner (in a real game this should be based on poker rules)
    int winnerIndex = rand() % NUM_HANDS;
    printf("Congratulations Player %d! You're the winner!\n", winnerIndex + 1);
    
    printf("Thanks for playing! Another round, perhaps?\n");

    return 0;
}