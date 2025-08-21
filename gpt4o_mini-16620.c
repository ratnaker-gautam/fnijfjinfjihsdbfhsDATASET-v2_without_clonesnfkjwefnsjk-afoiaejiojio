//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_CARDS 52
#define NUM_PLAYERS 2
#define CARD_NAME_LENGTH 3
#define HAND_SIZE 5

typedef struct {
    char name[CARD_NAME_LENGTH];
    int value;
} Card;

typedef struct {
    Card hand[HAND_SIZE];
    int score;
} Player;

Card deck[NUM_CARDS];
Player players[NUM_PLAYERS];

void initializeDeck() {
    char *suits[] = {"H", "D", "S", "C"};
    char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};
    
    int index = 0;
    for(int i = 0; i < 4; i++) {
        for(int j = 0; j < 13; j++) {
            sprintf(deck[index].name, "%s%s", ranks[j], suits[i]);
            deck[index].value = j + 2; // 2 to 14 (A=14)
            index++;
        }
    }
}

void shuffleDeck() {
    for(int i = 0; i < NUM_CARDS; i++) {
        int randIndex = rand() % NUM_CARDS;
        Card temp = deck[i];
        deck[i] = deck[randIndex];
        deck[randIndex] = temp;
    }
}

void dealCards() {
    for(int i = 0; i < NUM_PLAYERS; i++) {
        for(int j = 0; j < HAND_SIZE; j++) {
            players[i].hand[j] = deck[i * HAND_SIZE + j];
        }
    }
}

void displayHand(Player player, int playerIndex) {
    printf("Player %d's hand: ", playerIndex + 1);
    for(int j = 0; j < HAND_SIZE; j++) {
        printf("%s ", player.hand[j].name);
    }
    printf("\n");
}

int calculateScore(Player player) {
    int score = 0;
    for(int j = 0; j < HAND_SIZE; j++) {
        score += player.hand[j].value;
    }
    return score;
}

void evaluateHands() {
    for(int i = 0; i < NUM_PLAYERS; i++) {
        players[i].score = calculateScore(players[i]);
    }
}

void announceWinner() {
    if(players[0].score > players[1].score) {
        printf("Player 1 wins with a score of %d!\n", players[0].score);
    } else if(players[0].score < players[1].score) {
        printf("Player 2 wins with a score of %d!\n", players[1].score);
    } else {
        printf("It's a tie with both scoring %d!\n", players[0].score);
    }
}

int main() {
    srand(time(NULL));
    initializeDeck();
    shuffleDeck();
    dealCards();

    for(int i = 0; i < NUM_PLAYERS; i++) {
        displayHand(players[i], i);
    }

    evaluateHands();
    announceWinner();

    return 0;
}