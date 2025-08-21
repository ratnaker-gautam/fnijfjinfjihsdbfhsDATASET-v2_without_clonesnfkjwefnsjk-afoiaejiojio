//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define DECK_SIZE 52
#define HAND_SIZE 5
#define PLAYER_COUNT 2

typedef enum { HEARTS, DIAMONDS, CLUBS, SPADES } Suite;
typedef enum { TWO = 2, THREE, FOUR, FIVE, SIX, SEVEN, EIGHT, NINE, TEN, JACK = 11, QUEEN, KING, ACE } Rank;

typedef struct {
    Rank rank;
    Suite suite;
} Card;

typedef struct {
    Card hand[HAND_SIZE];
} Player;

Card deck[DECK_SIZE];
Player players[PLAYER_COUNT];

void initializeDeck() {
    int index = 0;
    for (Suite s = HEARTS; s <= SPADES; s++) {
        for (Rank r = TWO; r <= ACE; r++) {
            deck[index].rank = r;
            deck[index].suite = s;
            index++;
        }
    }
}

void shuffleDeck() {
    for (int i = DECK_SIZE - 1; i > 0; i--) {
        int j = rand() % (i + 1);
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
    }
}

void printCard(Card c) {
    const char* rankString[] = { "", "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A" };
    const char* suiteString[] = { "H", "D", "C", "S" };
    printf("%s%s ", rankString[c.rank], suiteString[c.suite]);
}

void printHand(Player p) {
    for (int i = 0; i < HAND_SIZE; i++) {
        printCard(p.hand[i]);
    }
    printf("\n");
}

int compareCards(const void* a, const void* b) {
    return ((Card*)a)->rank - ((Card*)b)->rank;
}

int evaluateHand(Player p) {
    // This is a simple evaluation for top card (could be expanded for more complex evaluations)
    qsort(p.hand, HAND_SIZE, sizeof(Card), compareCards);
    return p.hand[HAND_SIZE - 1].rank; // return rank of highest card
}

void determineWinner() {
    int scores[PLAYER_COUNT] = {0};
    for (int i = 0; i < PLAYER_COUNT; i++) {
        scores[i] = evaluateHand(players[i]);
    }

    if (scores[0] > scores[1]) {
        printf("You win!\n");
    } else if (scores[0] < scores[1]) {
        printf("Computer wins!\n");
    } else {
        printf("It's a tie!\n");
    }
}

int main() {
    srand(time(NULL));
    initializeDeck();
    shuffleDeck();
    dealHands();

    printf("Your hand: ");
    printHand(players[0]);
    
    printf("Computer's hand: ");
    printHand(players[1]);
    
    determineWinner();

    return 0;
}