//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_CARDS 52
#define NUM_PLAYERS 2
#define HAND_SIZE 5

typedef struct {
    char *suit;
    char *rank;
} Card;

typedef struct {
    Card hand[HAND_SIZE];
    int handSize;
} Player;

const char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
const char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "Jack", "Queen", "King", "Ace"};

Card deck[NUM_CARDS];

void initializeDeck() {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 13; j++) {
            deck[i * 13 + j].suit = (char *)suits[i];
            deck[i * 13 + j].rank = (char *)ranks[j];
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
    player->handSize = HAND_SIZE;
    for (int i = 0; i < HAND_SIZE; i++) {
        player->hand[i] = deck[i];
    }
}

void displayHand(Player *player) {
    printf("Hand: ");
    for (int i = 0; i < player->handSize; i++) {
        printf("%s of %s", player->hand[i].rank, player->hand[i].suit);
        if (i < player->handSize - 1) {
            printf(", ");
        }
    }
    printf("\n");
}

void discardCard(Player *player, int index) {
    if (index < 0 || index >= player->handSize) {
        printf("Invalid index!\n");
        return;
    }
    printf("Discarding: %s of %s\n", player->hand[index].rank, player->hand[index].suit);
    for (int i = index; i < player->handSize - 1; i++) {
        player->hand[i] = player->hand[i + 1];
    }
    player->handSize--;
}

void drawCard(Player *player, int cardIndex) {
    if (cardIndex < HAND_SIZE) {
        player->hand[player->handSize++] = deck[HAND_SIZE + cardIndex];
    } else {
        printf("No more cards in the deck.\n");
    }
}

int main() {
    srand(time(NULL));
    initializeDeck();
    shuffleDeck();

    Player players[NUM_PLAYERS];

    for (int i = 0; i < NUM_PLAYERS; i++) {
        dealCards(&players[i]);
        printf("Player %d's initial hand:\n", i + 1);
        displayHand(&players[i]);
    }

    int playerChoice;
    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("Player %d, choose a card to discard (0-%d): ", i + 1, players[i].handSize - 1);
        scanf("%d", &playerChoice);
        discardCard(&players[i], playerChoice);
        
        printf("Player %d, draw a new card from the deck (0-%d): ", i + 1, NUM_CARDS - HAND_SIZE - 1);
        scanf("%d", &playerChoice);
        drawCard(&players[i], playerChoice);
        
        printf("Player %d's new hand:\n", i + 1);
        displayHand(&players[i]);
    }

    return 0;
}