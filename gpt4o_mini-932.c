//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CARDS 52
#define HAND_SIZE 5
#define DECK_SIZE 52

typedef struct {
    char *face;
    char *suit;
} Card;

typedef struct {
    Card hand[HAND_SIZE];
    int score;
} Player;

Card deck[DECK_SIZE];
int topCard = 0;

// Function prototypes
void initializeDeck();
void shuffleDeck();
void dealCards(Player *player1, Player *player2);
void displayHand(Player player);
void calculateScore(Player *player);
int compareScores(Player player1, Player player2);
void playGame();

int main() {
    srand(time(NULL));  // Seed for random number generation
    playGame();
    return 0;
}

void initializeDeck() {
    const char *faces[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};
    const char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};

    for (int i = 0; i < 13; i++) {
        for (int j = 0; j < 4; j++) {
            deck[i * 4 + j].face = (char *)faces[i];
            deck[i * 4 + j].suit = (char *)suits[j];
        }
    }
}

void shuffleDeck() {
    for (int i = 0; i < DECK_SIZE; i++) {
        int r = rand() % DECK_SIZE;
        Card temp = deck[i];
        deck[i] = deck[r];
        deck[r] = temp;
    }
}

void dealCards(Player *player1, Player *player2) {
    for (int i = 0; i < HAND_SIZE; i++) {
        player1->hand[i] = deck[topCard++];
        player2->hand[i] = deck[topCard++];
    }
}

void displayHand(Player player) {
    for (int i = 0; i < HAND_SIZE; i++) {
        printf("%s of %s\n", player.hand[i].face, player.hand[i].suit);
    }
}

void calculateScore(Player *player) {
    // Simple scoring based on high card
    int highCardValue = 0;
    for (int i = 0; i < HAND_SIZE; i++) {
        if (strcmp(player->hand[i].face, "A") == 0) {
            highCardValue = 14; // Ace high
        } else if (strcmp(player->hand[i].face, "K") == 0) {
            highCardValue = 13;
        } else if (strcmp(player->hand[i].face, "Q") == 0) {
            highCardValue = 12;
        } else if (strcmp(player->hand[i].face, "J") == 0) {
            highCardValue = 11;
        } else {
            highCardValue = atoi(player->hand[i].face);
        }
        if (highCardValue > player->score) {
            player->score = highCardValue;
        }
    }
}

int compareScores(Player player1, Player player2) {
    if (player1.score > player2.score) {
        return 1; // Player 1 wins
    } else if (player1.score < player2.score) {
        return -1; // Player 2 wins
    } else {
        return 0; // Tie
    }
}

void playGame() {
    Player player1 = {{0}, 0};
    Player player2 = {{0}, 0};

    initializeDeck();
    shuffleDeck();
    dealCards(&player1, &player2);

    printf("Player 1's hand:\n");
    displayHand(player1);
    
    printf("\nPlayer 2's hand:\n");
    displayHand(player2);

    calculateScore(&player1);
    calculateScore(&player2);
    
    printf("\nPlayer 1's score: %d\n", player1.score);
    printf("Player 2's score: %d\n", player2.score);

    int result = compareScores(player1, player2);
    if (result == 1) {
        printf("Player 1 wins!\n");
    } else if (result == -1) {
        printf("Player 2 wins!\n");
    } else {
        printf("It's a tie!\n");
    }
}