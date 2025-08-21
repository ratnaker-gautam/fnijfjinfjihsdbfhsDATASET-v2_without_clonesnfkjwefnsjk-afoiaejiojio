//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_CARDS 52
#define HAND_SIZE 5
#define MAX_PLAYERS 2

const char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
const char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};

typedef struct {
    char *name;
    char hand[HAND_SIZE][3];
    int score;
} Player;

void initializeDeck(char deck[NUM_CARDS][3]);
void shuffleDeck(char deck[NUM_CARDS][3]);
void dealCards(char deck[NUM_CARDS][3], Player *player1, Player *player2);
void displayHand(Player *player);
int calculateScore(char hand[HAND_SIZE][3]);
void playRound(Player *player1, Player *player2);
void determineWinner(Player *player1, Player *player2);
void disposeDeck(char deck[NUM_CARDS][3]);

int main() {
    srand(time(NULL));  // Seed for random number generator
    char deck[NUM_CARDS][3];
    Player player1 = {"Player 1", {0}, 0};
    Player player2 = {"Computer", {0}, 0};

    initializeDeck(deck);
    shuffleDeck(deck);
    dealCards(deck, &player1, &player2);
    
    playRound(&player1, &player2);
    determineWinner(&player1, &player2);
    
    return 0;
}

void initializeDeck(char deck[NUM_CARDS][3]) {
    for (int i = 0; i < NUM_CARDS; i++) {
        int rank = i % 13;
        int suit = i / 13;
        sprintf(deck[i], "%s%s", ranks[rank], suits[suit]);
    }
}

void shuffleDeck(char deck[NUM_CARDS][3]) {
    for (int i = 0; i < NUM_CARDS; i++) {
        int j = rand() % NUM_CARDS;
        char temp[3];
        strcpy(temp, deck[i]);
        strcpy(deck[i], deck[j]);
        strcpy(deck[j], temp);
    }
}

void dealCards(char deck[NUM_CARDS][3], Player *player1, Player *player2) {
    for (int i = 0; i < HAND_SIZE; i++) {
        strcpy(player1->hand[i], deck[i]);
        strcpy(player2->hand[i], deck[HAND_SIZE + i]);
    }
}

void displayHand(Player *player) {
    printf("%s's hand: ", player->name);
    for (int i = 0; i < HAND_SIZE; i++) {
        printf("%s ", player->hand[i]);
    }
    printf("\n");
}

int calculateScore(char hand[HAND_SIZE][3]) {
    // Simple scoring based on the rank of the highest card
    int score = 0;
    for (int i = 0; i < HAND_SIZE; i++) {
        for (int j = 0; j < 13; j++) {
            if (strcmp(hand[i], ranks[j]) == 0) {
                score += j + 2; // Add rank value (2 to 14)
            }
        }
    }
    return score;
}

void playRound(Player *player1, Player *player2) {
    player1->score = calculateScore(player1->hand);
    player2->score = calculateScore(player2->hand);
    displayHand(player1);
    displayHand(player2);
}

void determineWinner(Player *player1, Player *player2) {
    if (player1->score > player2->score) {
        printf("%s wins with a score of %d!\n", player1->name, player1->score);
    } else if (player1->score < player2->score) {
        printf("%s wins with a score of %d!\n", player2->name, player2->score);
    } else {
        printf("It's a tie! Both players scored %d.\n", player1->score);
    }
}

void disposeDeck(char deck[NUM_CARDS][3]) {
    // Not explicitly used in this simple game, but can be implemented to free memory if needed.
}