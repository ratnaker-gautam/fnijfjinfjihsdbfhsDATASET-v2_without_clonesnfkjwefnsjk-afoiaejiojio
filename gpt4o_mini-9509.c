//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CARDS_IN_DECK 52
#define HAND_SIZE 5

typedef enum { HEARTS, DIAMONDS, CLUBS, SPADES } Suit;
typedef enum { TWO=2, THREE, FOUR, FIVE, SIX, SEVEN, EIGHT, NINE, TEN, JACK=11, QUEEN, KING, ACE=14 } Rank;

typedef struct {
    Rank rank;
    Suit suit;
} Card;

typedef struct {
    Card hand[HAND_SIZE];
} Player;

Card deck[CARDS_IN_DECK];

void shuffleDeck() {
    for (int i = 0; i < CARDS_IN_DECK; i++) {
        int j = rand() % CARDS_IN_DECK;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void initializeDeck() {
    int idx = 0;
    for (Suit s = HEARTS; s <= SPADES; s++) {
        for (Rank r = TWO; r <= ACE; r++) {
            deck[idx].suit = s;
            deck[idx].rank = r;
            idx++;
        }
    }
}

void dealCards(Player *player) {
    for (int i = 0; i < HAND_SIZE; i++) {
        player->hand[i] = deck[i];
    }
}

void printCard(Card card) {
    const char *rankNames[] = { "", "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A" };
    const char *suitNames[] = { "H", "D", "C", "S" };
    printf("%s%s ", rankNames[card.rank], suitNames[card.suit]);
}

void printPlayerHand(Player *player) {
    printf("Player's Hand: ");
    for (int i = 0; i < HAND_SIZE; i++) {
        printCard(player->hand[i]);
    }
    printf("\n");
}

// Helper function to compare Card ranks
int compareCards(const void *a, const void *b) {
    return ((Card*)a)->rank - ((Card*)b)->rank;
}

void sortHand(Player *player) {
    qsort(player->hand, HAND_SIZE, sizeof(Card), compareCards);
}

int main() {
    srand(time(NULL));
    initializeDeck();
    shuffleDeck();
    
    Player player;
    dealCards(&player);
    
    sortHand(&player);
    printPlayerHand(&player);
    
    // Note: This is where you could add game logic for poker hands like pairs, straights, etc.

    return 0;
}