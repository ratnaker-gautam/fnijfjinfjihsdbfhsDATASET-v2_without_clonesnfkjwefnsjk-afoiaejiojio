//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Define constants
#define DECK_SIZE 52
#define HAND_SIZE 5
#define SUITS 4
#define RANKS 13

const char *suit_names[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
const char *rank_names[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "Jack", "Queen", "King", "Ace"};

typedef struct {
    int rank;
    int suit;
} Card;

typedef struct {
    Card hand[HAND_SIZE];
    int score;
} Player;

// Function prototypes
void initializeDeck(Card *deck);
void shuffleDeck(Card *deck);
void dealCards(Card *deck, Player *player);
void printHand(Player *player);
int calculateScore(Player *player);
void determineWinner(Player *player1, Player *player2);

int main() {
    srand(time(NULL)); // Seed for random number generation

    Card deck[DECK_SIZE];
    Player player1, player2;

    printf("Welcome to the Lively Poker Game!\n");
    printf("===================================\n");

    initializeDeck(deck);
    shuffleDeck(deck);

    // Deal cards to players
    dealCards(deck, &player1);
    dealCards(deck, &player2);

    printf("\nPlayer 1's Hand:\n");
    printHand(&player1);

    printf("\nPlayer 2's Hand:\n");
    printHand(&player2);

    // Calculate scores
    player1.score = calculateScore(&player1);
    player2.score = calculateScore(&player2);
    printf("\nPlayer 1's Score: %d\n", player1.score);
    printf("Player 2's Score: %d\n", player2.score);

    // Determine the winner
    determineWinner(&player1, &player2);

    printf("\nThank you for playing! Until next time!\n");
    return 0;
}

void initializeDeck(Card *deck) {
    int index = 0;
    for (int suit = 0; suit < SUITS; ++suit) {
        for (int rank = 0; rank < RANKS; ++rank) {
            deck[index].rank = rank;
            deck[index].suit = suit;
            index++;
        }
    }
}

void shuffleDeck(Card *deck) {
    for (int i = 0; i < DECK_SIZE; i++) {
        int j = rand() % DECK_SIZE;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void dealCards(Card *deck, Player *player) {
    for (int i = 0; i < HAND_SIZE; i++) {
        player->hand[i] = deck[i];
    }
}

void printHand(Player *player) {
    for (int i = 0; i < HAND_SIZE; i++) {
        printf("%s of %s\n", rank_names[player->hand[i].rank], suit_names[player->hand[i].suit]);
    }
}

int calculateScore(Player *player) {
    int score = 0;
    for (int i = 0; i < HAND_SIZE; i++) {
        score += player->hand[i].rank + 2; // Jack = 11, Queen = 12, King = 13, Ace = 14
    }
    return score;
}

void determineWinner(Player *player1, Player *player2) {
    if (player1->score > player2->score) {
        printf("🎉 Player 1 Wins! 🎉\n");
    } else if (player2->score > player1->score) {
        printf("🎉 Player 2 Wins! 🎉\n");
    } else {
        printf("It's a Tie! 🤝\n");
    }
}