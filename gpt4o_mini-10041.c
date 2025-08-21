//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define TOTAL_CARDS 52
#define HAND_SIZE 5
#define PLAYER_COUNT 2

typedef struct {
    char *face;
    char *suit;
} Card;

Card deck[TOTAL_CARDS];
Card playerHands[PLAYER_COUNT][HAND_SIZE];

void initializeDeck() {
    const char *faces[] = { "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A" };
    const char *suits[] = { "Hearts", "Diamonds", "Clubs", "Spades" };

    int index = 0;
    for(int i = 0; i < 13; i++) {
        for(int j = 0; j < 4; j++) {
            deck[index].face = (char *)faces[i];
            deck[index].suit = (char *)suits[j];
            index++;
        }
    }
}

void shuffleDeck() {
    for(int i = TOTAL_CARDS - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void dealHands() {
    for(int i = 0; i < PLAYER_COUNT; i++) {
        for(int j = 0; j < HAND_SIZE; j++) {
            playerHands[i][j] = deck[i * HAND_SIZE + j];
        }
    }
}

void printHand(int player) {
    printf("Player %d's hand:\n", player + 1);
    for(int i = 0; i < HAND_SIZE; i++) {
        printf("%s of %s\n", playerHands[player][i].face, playerHands[player][i].suit);
    }
}

int compareHands(int player1, int player2) {
    // Simplified hand comparison for example purposes
    // Just comparing the first card of each hand
    int value1 = (strcmp(playerHands[player1][0].face, "A") == 0) ? 14 :
                 (strcmp(playerHands[player1][0].face, "K") == 0) ? 13 :
                 (strcmp(playerHands[player1][0].face, "Q") == 0) ? 12 :
                 (strcmp(playerHands[player1][0].face, "J") == 0) ? 11 :
                 atoi(playerHands[player1][0].face);

    int value2 = (strcmp(playerHands[player2][0].face, "A") == 0) ? 14 :
                 (strcmp(playerHands[player2][0].face, "K") == 0) ? 13 :
                 (strcmp(playerHands[player2][0].face, "Q") == 0) ? 12 :
                 (strcmp(playerHands[player2][0].face, "J") == 0) ? 11 :
                 atoi(playerHands[player2][0].face);

    if(value1 > value2) return 1;
    else if(value2 > value1) return 2;
    return 0; // tie
}

int main() {
    srand(time(NULL));
    initializeDeck();
    shuffleDeck();
    dealHands();

    for(int i = 0; i < PLAYER_COUNT; i++) {
        printHand(i);
    }

    int winner = compareHands(0, 1);
    if(winner) {
        printf("Player %d wins!\n", winner);
    } else {
        printf("It's a tie!\n");
    }

    return 0;
}