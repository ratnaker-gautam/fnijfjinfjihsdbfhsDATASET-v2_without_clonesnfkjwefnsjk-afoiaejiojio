//MISTRAL-7B DATASET v1.0 Category: Automated Fortune Teller ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NUM_CARDS 40
#define CARD_LEN 20

typedef struct {
    char name[CARD_LEN];
    int value;
} Card;

Card cards[NUM_CARDS];

void initCards() {
    int i;
    for (i = 0; i < NUM_CARDS; i++) {
        strcpy(cards[i].name, "Card");
        cards[i].value = rand() % 10 + 1;
    }

    // Special cards
    strcpy(cards[NUM_CARDS - 1].name, "Death");
    cards[NUM_CARDS - 1].value = 0;
    strcpy(cards[NUM_CARDS - 2].name, "The Fool");
    cards[NUM_CARDS - 2].value = 22;
}

void shuffleCards() {
    int i, j, temp;
    for (i = NUM_CARDS - 1; i > 0; i--) {
        j = rand() % (i + 1);
        temp = cards[i].value;
        cards[i].value = cards[j].value;
        cards[j].value = temp;
    }
}

int getCardIndexByName(const char *name) {
    int i;
    for (i = 0; i < NUM_CARDS; i++) {
        if (strcmp(cards[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void printCard(const Card *card) {
    printf("%s: %d\n", card->name, card->value);
}

int main() {
    srand(time(NULL));

    initCards();
    shuffleCards();

    Card hand[3];

    int i;
    for (i = 0; i < 3; i++) {
        hand[i] = cards[rand() % NUM_CARDS];
        printCard(&hand[i]);
    }

    int fortune = 0;

    if (strcmp(hand[0].name, "The Fool") == 0) {
        fortune += 5;
    }
    if (strcmp(hand[1].name, "Death") == 0) {
        fortune -= 10;
    }
    if (strcmp(hand[2].name, "The Star") == 0) {
        fortune += 3;
    }

    printf("Fortune: %d\n", fortune);

    return 0;
}