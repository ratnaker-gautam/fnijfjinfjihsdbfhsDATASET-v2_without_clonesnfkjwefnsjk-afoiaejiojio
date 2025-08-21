//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define DECK_SIZE 52
#define HAND_SIZE 5
#define PLAYER_COUNT 2

typedef struct {
    char rank[3];
    char suit[9];
} Card;

typedef struct {
    Card hand[HAND_SIZE];
    int score;
} Player;

Card deck[DECK_SIZE];
Player players[PLAYER_COUNT];

void initializeDeck() {
    char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};
    char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
    
    int index = 0;
    for (int i = 0; i < 13; i++) {
        for (int j = 0; j < 4; j++) {
            strcpy(deck[index].rank, ranks[i]);
            strcpy(deck[index].suit, suits[j]);
            index++;
        }
    }
}

void shuffleDeck() {
    srand(time(NULL));
    for (int i = 0; i < DECK_SIZE; i++) {
        int j = rand() % DECK_SIZE;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void dealHands() {
    for (int i = 0; i < PLAYER_COUNT; i++) {
        for (int j = 0; j < HAND_SIZE; j++) {
            players[i].hand[j] = deck[i * HAND_SIZE + j];
        }
        players[i].score = 0; // Reset score for new hand
    }
}

void printHand(Player player) {
    printf("Hand: ");
    for (int i = 0; i < HAND_SIZE; i++) {
        printf("%s of %s, ", player.hand[i].rank, player.hand[i].suit);
    }
    printf("\n");
}

int evaluateHand(Player player) {
    // A simple scoring system based on high card
    int highCardValue = 0;
    for (int i = 0; i < HAND_SIZE; i++) {
        if (strcmp(player.hand[i].rank, "A") == 0) highCardValue = 14;
        else if (strcmp(player.hand[i].rank, "K") == 0) highCardValue = 13;
        else if (strcmp(player.hand[i].rank, "Q") == 0) highCardValue = 12;
        else if (strcmp(player.hand[i].rank, "J") == 0) highCardValue = 11;
        else highCardValue = atoi(player.hand[i].rank);
        
        if (highCardValue > player.score) {
            player.score = highCardValue;
        }
    }
    return player.score;
}

void playGame() {
    initializeDeck();
    shuffleDeck();
    dealHands();
    
    for (int i = 0; i < PLAYER_COUNT; i++) {
        printf("Player %d:\n", i + 1);
        printHand(players[i]);
        int score = evaluateHand(players[i]);
        printf("Score: %d\n\n", score);
    }
    
    if (players[0].score > players[1].score) {
        printf("Player 1 wins!\n");
    } else if (players[0].score < players[1].score) {
        printf("Player 2 wins!\n");
    } else {
        printf("It's a tie!\n");
    }
}

int main() {
    playGame();
    return 0;
}