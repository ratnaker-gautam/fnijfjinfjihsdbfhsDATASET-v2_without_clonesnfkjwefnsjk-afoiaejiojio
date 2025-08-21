//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define DECK_SIZE 52
#define HAND_SIZE 5
#define BET_AMOUNT 10

typedef struct {
    char suit[9];
    char value[3];
} Card;

typedef struct {
    Card hand[HAND_SIZE];
    int handValue;
} Player;

Card deck[DECK_SIZE];
int deckIndex = 0;

void createDeck() {
    const char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
    const char *values[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 13; j++) {
            strcpy(deck[deckIndex].suit, suits[i]);
            strcpy(deck[deckIndex].value, values[j]);
            deckIndex++;
        }
    }
}

void shuffleDeck() {
    srand(time(NULL));
    for (int i = 0; i < DECK_SIZE; i++) {
        int randIndex = rand() % DECK_SIZE;
        Card temp = deck[i];
        deck[i] = deck[randIndex];
        deck[randIndex] = temp;
    }
}

void dealHand(Player *player) {
    for (int i = 0; i < HAND_SIZE; i++) {
        player->hand[i] = deck[deckIndex++];
    }
}

int calculateHandValue(Player *player) {
    int value = 0;
    for (int i = 0; i < HAND_SIZE; i++) {
        if (strcmp(player->hand[i].value, "A") == 0) {
            value += 11; // Initially, Aces are worth 11
        } else if (strcmp(player->hand[i].value, "K") == 0 || strcmp(player->hand[i].value, "Q") == 0 || strcmp(player->hand[i].value, "J") == 0) {
            value += 10; // Face cards are worth 10
        } else {
            value += atoi(player->hand[i].value); // Other cards worth their face value
        }
    }
    return value;
}

void displayHand(Player *player) {
    for (int i = 0; i < HAND_SIZE; i++) {
        printf("%s of %s\n", player->hand[i].value, player->hand[i].suit);
    }
}

void playGame() {
    Player player;
    Player dealer;
    char choice;

    createDeck();
    shuffleDeck();
    deckIndex = 0;

    dealHand(&player);
    dealHand(&dealer);

    printf("Your Hand:\n");
    displayHand(&player);
    player.handValue = calculateHandValue(&player);
    printf("Your Hand Value: %d\n", player.handValue);
    
    printf("Dealer's Hand:\n");
    displayHand(&dealer);
    dealer.handValue = calculateHandValue(&dealer);
    printf("Dealer's Hand Value: %d\n", dealer.handValue);

    printf("Do you want to bet (Y/N)? ");
    scanf(" %c", &choice);

    if (choice == 'Y' || choice == 'y') {
        printf("You placed a bet of $%d\n", BET_AMOUNT);
        if (player.handValue > dealer.handValue) {
            printf("You win!\n");
        } else if (player.handValue < dealer.handValue) {
            printf("Dealer wins!\n");
        } else {
            printf("It's a tie!\n");
        }
    } else {
        printf("Game ended without a bet.\n");
    }
}

int main() {
    printf("Welcome to the Simple Poker Game!\n");
    playGame();
    return 0;
}