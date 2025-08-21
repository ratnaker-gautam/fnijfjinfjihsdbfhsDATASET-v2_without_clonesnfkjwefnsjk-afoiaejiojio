//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_CARDS 52
#define HAND_SIZE 5

const char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
const char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};

typedef struct {
    char rank[3];
    char suit[10];
} Card;

typedef struct {
    Card hand[HAND_SIZE];
    int score; // Store hand score
} Player;

Card deck[NUM_CARDS];

// Function prototypes
void initializeDeck();
void shuffleDeck();
void dealCards(Player *player);
int evaluateHand(Player player);
void displayHand(Player player, const char *name);
void determineWinner(Player player, Player dealer);

int main() {
    srand(time(NULL)); // Seed random number generator

    Player player, dealer;
    initializeDeck();
    shuffleDeck();
    
    printf("Welcome to Five Card Draw Poker!\n");

    dealCards(&player);
    dealCards(&dealer);

    displayHand(player, "Player");
    displayHand(dealer, "Dealer");

    player.score = evaluateHand(player);
    dealer.score = evaluateHand(dealer);

    determineWinner(player, dealer);
    
    return 0;
}

void initializeDeck() {
    for (int i = 0; i < 52; i++) {
        sprintf(deck[i].rank, "%s", ranks[i % 13]);
        sprintf(deck[i].suit, "%s", suits[i / 13]);
    }
}

void shuffleDeck() {
    for (int i = 0; i < NUM_CARDS; i++) {
        int j = rand() % NUM_CARDS;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void dealCards(Player *player) {
    for (int i = 0; i < HAND_SIZE; i++) {
        player->hand[i] = deck[i];
    }
}

int evaluateHand(Player player) {
    // Simplified scoring: count high card
    int score = 0;
    for (int i = 0; i < HAND_SIZE; i++) {
        for (int j = 0; j < 13; j++) {
            if (strcmp(player.hand[i].rank, ranks[j]) == 0) {
                score += (j + 2); // 2 is the lowest rank
            }
        }
    }
    return score;
}

void displayHand(Player player, const char *name) {
    printf("%s's Hand:\n", name);
    for (int i = 0; i < HAND_SIZE; i++) {
        printf("%s of %s\n", player.hand[i].rank, player.hand[i].suit);
    }
    printf("\n");
}

void determineWinner(Player player, Player dealer) {
    printf("Player score: %d\n", player.score);
    printf("Dealer score: %d\n", dealer.score);

    if (player.score > dealer.score) {
        printf("Player wins!\n");
    } else if (dealer.score > player.score) {
        printf("Dealer wins!\n");
    } else {
        printf("It's a tie!\n");
    }
}