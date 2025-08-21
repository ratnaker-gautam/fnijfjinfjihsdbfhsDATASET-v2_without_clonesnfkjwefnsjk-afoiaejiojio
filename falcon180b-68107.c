//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define STACK_SIZE 100

typedef struct {
    char *name;
    int value;
} Card;

void initialize_deck(Card deck[]) {
    for (int i = 0; i < 52; i++) {
        deck[i].name = malloc(20 * sizeof(char));
        sprintf(deck[i].name, "Card %d", i + 1);
        deck[i].value = i + 1;
    }
}

void shuffle_deck(Card deck[]) {
    for (int i = 0; i < 52; i++) {
        int j = rand() % 52;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void print_deck(Card deck[]) {
    for (int i = 0; i < 52; i++) {
        printf("%s (%d)\n", deck[i].name, deck[i].value);
    }
}

void free_deck(Card deck[]) {
    for (int i = 0; i < 52; i++) {
        free(deck[i].name);
    }
    free(deck);
}

int main() {
    srand(time(NULL));

    Card deck[52];
    initialize_deck(deck);
    shuffle_deck(deck);
    print_deck(deck);

    free_deck(deck);

    return 0;
}