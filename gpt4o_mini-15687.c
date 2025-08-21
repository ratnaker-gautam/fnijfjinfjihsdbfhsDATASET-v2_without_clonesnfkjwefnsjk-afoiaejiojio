//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define DECK_SIZE 52
#define HAND_SIZE 5
#define PLAYER_COUNT 2
#define ROUNDS 3

typedef struct {
    char suit[9];
    char value[3];
} Card;

typedef struct {
    Card hand[HAND_SIZE];
    int score;
    char name[20];
} Player;

Card deck[DECK_SIZE];
int topCard = 0;

void initializeDeck() {
    const char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
    const char *values[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};
    
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 13; j++) {
            strcpy(deck[i * 13 + j].suit, suits[i]);
            strcpy(deck[i * 13 + j].value, values[j]);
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

void dealCards(Player *players) {
    for (int i = 0; i < PLAYER_COUNT; i++) {
        for (int j = 0; j < HAND_SIZE; j++) {
            players[i].hand[j] = deck[topCard++];
        }
    }
}

void printCards(Player player) {
    printf("%s's hand:\n", player.name);
    for (int i = 0; i < HAND_SIZE; i++) {
        printf("%s of %s\n", player.hand[i].value, player.hand[i].suit);
    }
}

void evaluateHand(Player *player) {
    // A simple scoring system: counting unique values
    int valueCount[15] = {0}; // Count for 2-Ace

    for (int i = 0; i < HAND_SIZE; i++) {
        int valueIndex = player->hand[i].value[0] >= '2' && player->hand[i].value[0] <= '9' ? 
                         player->hand[i].value[0] - '0' - 2 :
                         (player->hand[i].value[0] == 'A' ? 12 : 9 + (player->hand[i].value[0] - 'A'));
        valueCount[valueIndex]++;
    }

    int pairs = 0, threeOfAKind = 0;
    for (int i = 0; i < 15; i++) {
        if (valueCount[i] == 2) pairs++;
        if (valueCount[i] == 3) threeOfAKind++;
    }

    if (threeOfAKind > 0) {
        player->score = 3; // Three of a Kind
    } else if (pairs >= 2) {
        player->score = 2; // Two Pairs
    } else if (pairs == 1) {
        player->score = 1; // One Pair
    } else {
        player->score = 0; // High card
    }
}

void declareWinner(Player *players) {
    int highestScore = -1;
    int winnerIndex = -1;

    for (int i = 0; i < PLAYER_COUNT; i++) {
        if (players[i].score > highestScore) {
            highestScore = players[i].score;
            winnerIndex = i;
        }
    }

    if (winnerIndex != -1) {
        printf("The winner is %s with a score of %d!\n", players[winnerIndex].name, players[winnerIndex].score);
    }
}

int main() {
    srand(time(NULL));
    initializeDeck();
    shuffleDeck();

    Player players[PLAYER_COUNT] = {{"Player 1", {0}, 0}, {"Player 2", {0}, 0}};
    
    printf("Welcome to Visionary Poker!\n");
    printf("There will be %d rounds.\n", ROUNDS);

    for (int round = 0; round < ROUNDS; round++) {
        printf("\n--- Round %d ---\n", round + 1);
        topCard = 0; // Reset the card distribution for each round
        dealCards(players);
        
        for (int i = 0; i < PLAYER_COUNT; i++) {
            printCards(players[i]);
            evaluateHand(&players[i]);
        }
        
        declareWinner(players);
    }
    
    printf("Thank you for playing Visionary Poker! See you next time!\n");
    return 0;
}