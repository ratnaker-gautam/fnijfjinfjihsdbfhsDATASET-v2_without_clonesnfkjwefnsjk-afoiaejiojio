//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARDS 52
#define CARDS_IN_HAND 5
#define NUM_PLAYERS 2
#define MAX_NAME_LENGTH 30

typedef enum { HEARTS, DIAMONDS, CLUBS, SPADES } Suit;
typedef struct {
    int value; // 0-12 representing Ace to King
    Suit suit;
} Card;

typedef struct {
    char name[MAX_NAME_LENGTH];
    Card hand[CARDS_IN_HAND];
} Player;

Card deck[NUM_CARDS];

void initializeDeck() {
    int index = 0;
    for (int suit = 0; suit < 4; suit++) {
        for (int value = 0; value < 13; value++) {
            deck[index].value = value;
            deck[index].suit = suit;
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
    for (int i = 0; i < CARDS_IN_HAND; i++) {
        player->hand[i] = deck[CARDS_IN_HAND * rand() % (NUM_CARDS / CARDS_IN_HAND)];
    }
}

void printCard(Card card) {
    char *suits[] = { "Hearts", "Diamonds", "Clubs", "Spades" };
    char *values[] = { "Ace", "2", "3", "4", "5", "6", "7", "8", "9", "10", "Jack", "Queen", "King" };
    printf("%s of %s\n", values[card.value], suits[card.suit]);
}

void printPlayerHand(Player player) {
    printf("%s's Hand:\n", player.name);
    for (int i = 0; i < CARDS_IN_HAND; i++) {
        printCard(player.hand[i]);
    }
}

int evaluateHand(Card hand[]) {
    int valueCount[13] = {0};
    for (int i = 0; i < CARDS_IN_HAND; i++) {
        valueCount[hand[i].value]++;
    }
    for (int i = 0; i < 13; i++) {
        if (valueCount[i] == 2) return 1; // Pair
    }
    return 0; // No Pair
}

int main() {
    srand(time(NULL));
    initializeDeck();
    shuffleDeck();

    Player players[NUM_PLAYERS];
    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("Enter the name of player %d: ", i + 1);
        fgets(players[i].name, MAX_NAME_LENGTH, stdin);
        players[i].name[strcspn(players[i].name, "\n")] = 0; // Remove newline character

        dealCards(&players[i]);
        printPlayerHand(players[i]);
    }

    for (int i = 0; i < NUM_PLAYERS; i++) {
        if (evaluateHand(players[i].hand)) {
            printf("%s has a pair!\n", players[i].name);
        } else {
            printf("%s has no pair.\n", players[i].name);
        }
    }

    return 0;
}