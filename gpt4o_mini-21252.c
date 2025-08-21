//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define HAND_SIZE 5
#define DECK_SIZE 52
#define PLAYERS 2

typedef struct {
    char *suits[4];
    char *ranks[13];
    char *deck[DECK_SIZE];
} Deck;

typedef struct {
    char *hand[HAND_SIZE];
    int chips;
    char name[20];
} Player;

void initializeDeck(Deck *d) {
    d->suits[0] = "Hearts";
    d->suits[1] = "Diamonds";
    d->suits[2] = "Clubs";
    d->suits[3] = "Spades";
    
    d->ranks[0] = "2";
    d->ranks[1] = "3";
    d->ranks[2] = "4";
    d->ranks[3] = "5";
    d->ranks[4] = "6";
    d->ranks[5] = "7";
    d->ranks[6] = "8";
    d->ranks[7] = "9";
    d->ranks[8] = "10";
    d->ranks[9] = "J";
    d->ranks[10] = "Q";
    d->ranks[11] = "K";
    d->ranks[12] = "A";

    int index = 0;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 13; j++) {
            d->deck[index++] = malloc(30 * sizeof(char));
            sprintf(d->deck[index - 1], "%s of %s", d->ranks[j], d->suits[i]);
        }
    }
}

void shuffleDeck(Deck *d) {
    for (int i = DECK_SIZE - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        char *temp = d->deck[i];
        d->deck[i] = d->deck[j];
        d->deck[j] = temp;
    }
}

void dealHands(Deck *d, Player players[]) {
    for (int i = 0; i < PLAYERS; i++) {
        for (int j = 0; j < HAND_SIZE; j++) {
            players[i].hand[j] = d->deck[i * HAND_SIZE + j];
        }
    }
}

void printHand(Player *player) {
    printf("%s's hand:\n", player->name);
    for (int i = 0; i < HAND_SIZE; i++) {
        printf("%s\n", player->hand[i]);
    }
}

int main() {
    srand(time(NULL));

    Deck deck;
    initializeDeck(&deck);
    shuffleDeck(&deck);

    Player players[PLAYERS] = {
        { .chips = 1000, .name = "Alice" },
        { .chips = 1000, .name = "Bob" }
    };

    dealHands(&deck, players);

    for (int i = 0; i < PLAYERS; i++) {
        printHand(&players[i]);
        printf("Chips remaining: %d\n", players[i].chips);
    }

    int playerActions[PLAYERS] = {0}; // 0: call, 1: fold
    for (int i = 0; i < PLAYERS; i++) {
        printf("%s, do you want to Call (0) or Fold (1)? ", players[i].name);
        scanf("%d", &playerActions[i]);
    }

    // Determine the winner based on the actions
    for (int i = 0; i < PLAYERS; i++) {
        if (playerActions[i] == 1) {
            printf("%s folds!\n", players[i].name);
        } else {
            printf("%s calls!\n", players[i].name);
        }
    }

    printf("Game Over!\n");
    // Free memory for the deck
    for (int i = 0; i < DECK_SIZE; i++) {
        free(deck.deck[i]);
    }

    return 0;
}