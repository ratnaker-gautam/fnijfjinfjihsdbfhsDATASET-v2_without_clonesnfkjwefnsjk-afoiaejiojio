//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define DECK_SIZE 52
#define HAND_SIZE 5
#define SUITS 4
#define RANKS 13

const char *ranks[] = { "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A" };
const char *suits[] = { "Hearts", "Diamonds", "Clubs", "Spades" };

typedef struct {
    int rank;
    int suit;
} Card;

typedef struct {
    Card hand[HAND_SIZE];
} Player;

void shuffleDeck(Card *deck);
void dealCards(Card *deck, Player *player);
void printHand(Player *player);
int evaluateHand(Player *player);
void displayResult(int score);

int main() {
    Card deck[DECK_SIZE];
    Player player;

    // Prepare the deck
    for (int i = 0; i < DECK_SIZE; i++) {
        deck[i].rank = i % RANKS;
        deck[i].suit = i / RANKS;
    }

    srand(time(NULL));
    shuffleDeck(deck);
    dealCards(deck, &player);
    
    printHand(&player);
    int score = evaluateHand(&player);
    displayResult(score);

    return 0;
}

void shuffleDeck(Card *deck) {
    for (int i = 0; i < DECK_SIZE; i++) {
        int randIndex = rand() % DECK_SIZE;
        Card temp = deck[i];
        deck[i] = deck[randIndex];
        deck[randIndex] = temp;
    }
}

void dealCards(Card *deck, Player *player) {
    for (int i = 0; i < HAND_SIZE; i++) {
        player->hand[i] = deck[i];
    }
}

void printHand(Player *player) {
    printf("Your Hand:\n");
    for (int i = 0; i < HAND_SIZE; i++) {
        printf("%s of %s\n", ranks[player->hand[i].rank], suits[player->hand[i].suit]);
    }
}

int evaluateHand(Player *player) {
    int score = 0; // Arbitrary scoring

    for (int i = 0; i < HAND_SIZE; i++) {
        score += player->hand[i].rank + 2; // Adding 2 to make it start from 2
    }

    // Simple condition to increase score if all ranks are unique
    for (int i = 0; i < HAND_SIZE; i++) {
        for (int j = i + 1; j < HAND_SIZE; j++) {
            if (player->hand[i].rank == player->hand[j].rank) {
                score -= 5; // Deduct points for duplicates
            }
        }
    }
    
    return score;
}

void displayResult(int score) {
    printf("Your Hand Score: %d\n", score);
    
    if (score >= 30) {
        printf("You have a Royal Hand! \n");
    } else if (score >= 20) {
        printf("You have a Winning Hand! \n");
    } else {
        printf("Better luck next time! \n");
    }
}