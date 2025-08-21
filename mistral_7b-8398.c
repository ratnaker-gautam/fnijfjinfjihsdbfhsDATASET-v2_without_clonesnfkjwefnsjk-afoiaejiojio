//MISTRAL-7B DATASET v1.0 Category: Automated Fortune Teller ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CARDS 13
#define NUM_CARDS 4

typedef struct {
    char name[10];
    int value;
} Card;

Card cards[MAX_CARDS] = {
    {"Empty Hand", 0},
    {"Ruined Tower, Curse", -5},
    {"Scavenged Scraps, Boon", 2},
    {"Gang Sign, Boon", 3},
    {"Mutated Rabbit, Curse", -3},
    {"Contaminated Water, Curse", -4},
    {"Radiation Puddle, Curse", -6},
    {"Broken Compass, Curse", -2},
    {"Fossilized Bones, Boon", 4},
    {"Makeshift Weapon, Boon", 5},
    {"Scavenged Gear, Boon", 6},
    {"Bandit's Mark, Curse", -1},
    {"Mystery Box, Random", 0}
};

void shuffleDeck(Card *deck, int numCards) {
    int i, j, temp;

    for (i = numCards - 1; i > 0; i--) {
        j = rand() % (i + 1);
        temp = deck[i].value;
        deck[i].value = deck[j].value;
        deck[j].value = temp;
    }
}

void dealHand(Card *hand, Card *deck, int numCards) {
    int i;

    for (i = 0; i < numCards; i++) {
        hand[i] = deck[0];
        memmove(deck, deck + 1, sizeof(Card) * (MAX_CARDS - 1));
    }
}

int calculateScore(Card *hand, int numCards) {
    int i, score = 0;

    for (i = 0; i < numCards; i++) {
        score += cards[hand[i].value].value;
    }

    return score;
}

void printHand(Card *hand, int numCards) {
    int i;

    printf("Your hand: ");
    for (i = 0; i < numCards; i++) {
        printf("%s ", cards[hand[i].value].name);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    Card playerHand[NUM_CARDS];
    Card deck[MAX_CARDS];

    shuffleDeck(deck, MAX_CARDS);
    dealHand(playerHand, deck, NUM_CARDS);

    printf("Welcome traveler to the ruins of the old world,\n");
    printf("where every card could be your salvation or your doom.\n\n");
    printf("You drew the following cards:\n");
    printHand(playerHand, NUM_CARDS);
    printf("\nYour score: %d\n", calculateScore(playerHand, NUM_CARDS));

    return 0;
}