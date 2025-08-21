//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARDS 52
#define HAND_SIZE 5

typedef struct Card {
    char *suit;
    char *value;
} Card;

typedef struct Player {
    char *name;
    Card hand[HAND_SIZE];
} Player;

Card deck[NUM_CARDS];
int topCard = 0;

void initializeDeck() {
    char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
    char *values[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};
    
    int index = 0;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 13; j++) {
            deck[index].suit = suits[i];
            deck[index].value = values[j];
            index++;
        }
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
        player->hand[i] = deck[topCard++];
    }
}

void printHand(Player player) {
    printf("%s's hand: ", player.name);
    for (int i = 0; i < HAND_SIZE; i++) {
        printf("%s of %s, ", player.hand[i].value, player.hand[i].suit);
    }
    printf("\n");
}

int compareHands(Player player1, Player player2) {
    int score1 = 0, score2 = 0;
    for (int i = 0; i < HAND_SIZE; i++) {
        score1 += (player1.hand[i].value[0] - '0') + (player1.hand[i].value[1] == '0' ? 10 : 0);
        score2 += (player2.hand[i].value[0] - '0') + (player2.hand[i].value[1] == '0' ? 10 : 0);
    }
    return score1 - score2;
}

void declareWinner(Player player1, Player player2) {
    int result = compareHands(player1, player2);
    if (result > 0) {
        printf("Alas, %s wins, leaving %s heartbroken!\n", player1.name, player2.name);
    } else if (result < 0) {
        printf("Alas, %s wins, leaving %s heartbroken!\n", player2.name, player1.name);
    } else {
        printf("In tragic unity, both lovers cannot part, for they have equal hands!\n");
    }
}

int main() {
    srand(time(NULL));
    initializeDeck();
    shuffleDeck();
    
    Player romeo = {"Romeo", {{0}}};
    Player juliet = {"Juliet", {{0}}};

    dealCards(&romeo);
    dealCards(&juliet);
    
    printHand(romeo);
    printHand(juliet);
    
    declareWinner(romeo, juliet);

    return 0;
}