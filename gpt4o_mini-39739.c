//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CARD_COUNT 52
#define HAND_SIZE 5

typedef struct {
    int value; // 0-12 representing A-K
    int suit;  // 0-3 representing Clubs, Diamonds, Hearts, Spades
} Card;

typedef struct {
    Card hand[HAND_SIZE];
} Player;

void initDeck(Card *deck) {
    int idx = 0;
    for (int suit = 0; suit < 4; suit++) {
        for (int value = 0; value < 13; value++) {
            deck[idx].value = value;
            deck[idx].suit = suit;
            idx++;
        }
    }
}

void shuffleDeck(Card *deck) {
    for (int i = 0; i < CARD_COUNT; i++) {
        int r = rand() % CARD_COUNT;
        Card temp = deck[i];
        deck[i] = deck[r];
        deck[r] = temp;
    }
}

void printCard(Card card) {
    const char *values[] = { "A", "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K" };
    const char *suits[] = { "C", "D", "H", "S" };
    printf("%s%s ", values[card.value], suits[card.suit]);
}

void printHand(Player player) {
    printf("Player's Hand: ");
    for (int i = 0; i < HAND_SIZE; i++) {
        printCard(player.hand[i]);
    }
    printf("\n");
}

void dealCards(Card *deck, Player *player) {
    for (int i = 0; i < HAND_SIZE; i++) {
        player->hand[i] = deck[i];
    }
}

int compareCard(const void *a, const void *b) {
    return ((Card *)a)->value - ((Card *)b)->value;
}

int hasStraight(Player player) {
    int values[HAND_SIZE];
    for (int i = 0; i < HAND_SIZE; i++) {
        values[i] = player.hand[i].value;
    }
    qsort(values, HAND_SIZE, sizeof(int), compareCard);
    for (int j = 0; j < HAND_SIZE - 1; j++) {
        if (values[j] + 1 != values[j + 1]) return 0;
    }
    return 1;
}

int hasFlush(Player player) {
    int suit = player.hand[0].suit;
    for (int i = 1; i < HAND_SIZE; i++) {
        if (player.hand[i].suit != suit) return 0;
    }
    return 1;
}

int evaluatePlayer(Player player) {
    if (hasStraight(player) && hasFlush(player)) {
        return 1; // Straight flush
    } else if (hasFlush(player)) {
        return 2; // Flush
    } else if (hasStraight(player)) {
        return 3; // Straight
    }
    return 0; // High card
}

void gameLoop() {
    Card deck[CARD_COUNT];
    Player player;

    initDeck(deck);
    shuffleDeck(deck);
    dealCards(deck, &player);

    printHand(player);
    
    int result = evaluatePlayer(player);
    switch (result) {
        case 1: printf("You have a Straight Flush!\n"); break;
        case 2: printf("You have a Flush!\n"); break;
        case 3: printf("You have a Straight!\n"); break;
        default: printf("You have no special combination. Just a high card.\n");
    }
}

int main() {
    srand(time(NULL));
    gameLoop();
    return 0;
}