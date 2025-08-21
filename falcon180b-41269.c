//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 4
#define COLS 4
#define NUM_CARDS 8

typedef struct {
    int row;
    int col;
    char value;
} Card;

void initDeck(Card deck[NUM_CARDS]) {
    int i;
    for (i = 0; i < NUM_CARDS; i++) {
        deck[i].value = 'A' + i;
        deck[i].row = -1;
        deck[i].col = -1;
    }
}

void shuffleDeck(Card deck[NUM_CARDS]) {
    int i, j, tempRow, tempCol;
    srand(time(NULL));
    for (i = 0; i < NUM_CARDS; i++) {
        do {
            deck[i].row = rand() % ROWS;
            deck[i].col = rand() % COLS;
        } while (deck[i].row == -1 || deck[i].col == -1);
    }
}

void printDeck(Card deck[NUM_CARDS]) {
    int i;
    for (i = 0; i < NUM_CARDS; i++) {
        printf("(%d,%d) %c\n", deck[i].row, deck[i].col, deck[i].value);
    }
}

void flipCard(Card deck[NUM_CARDS], int row, int col) {
    int i;
    for (i = 0; i < NUM_CARDS; i++) {
        if (deck[i].row == row && deck[i].col == col) {
            deck[i].value = deck[i].value == 'A'? 'K' : 'A';
            return;
        }
    }
}

int checkMatch(Card deck[NUM_CARDS], int numFlips) {
    int i;
    for (i = 0; i < NUM_CARDS; i++) {
        if (deck[i].value!= 'A' && deck[i].value!= 'K') {
            numFlips++;
            if (numFlips == NUM_CARDS) {
                return 1;
            }
        }
    }
    return 0;
}

int main() {
    Card deck[NUM_CARDS];
    int numFlips = 0, matches = 0;

    initDeck(deck);
    shuffleDeck(deck);
    printDeck(deck);

    while (1) {
        int row, col;
        printf("Enter row and column: ");
        scanf("%d%d", &row, &col);
        flipCard(deck, row, col);
        numFlips++;
        if (checkMatch(deck, numFlips)) {
            printf("Congratulations! You won in %d flips.\n", numFlips);
            break;
        }
    }

    return 0;
}