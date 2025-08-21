//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 4
#define COLS 4
#define NUM_CARDS 8

typedef struct {
    int row;
    int col;
} Card;

void initDeck(Card deck[NUM_CARDS]) {
    int i;
    for (i = 0; i < NUM_CARDS; i++) {
        deck[i].row = i / COLS;
        deck[i].col = i % COLS;
    }
}

void shuffleDeck(Card deck[NUM_CARDS]) {
    int i, j, tempRow, tempCol;
    srand(time(NULL));
    for (i = 0; i < NUM_CARDS; i++) {
        tempRow = deck[i].row;
        tempCol = deck[i].col;
        j = rand() % NUM_CARDS;
        deck[i].row = deck[j].row;
        deck[i].col = deck[j].col;
        deck[j].row = tempRow;
        deck[j].col = tempCol;
    }
}

void printDeck(Card deck[NUM_CARDS]) {
    int i;
    for (i = 0; i < NUM_CARDS; i++) {
        printf("(%d,%d) ", deck[i].row, deck[i].col);
    }
    printf("\n");
}

void flipCard(Card deck[NUM_CARDS], int row, int col) {
    int i;
    for (i = 0; i < NUM_CARDS; i++) {
        if (deck[i].row == row && deck[i].col == col) {
            deck[i].row = -1;
            deck[i].col = -1;
            return;
        }
    }
}

int checkMatch(Card deck[NUM_CARDS]) {
    int i;
    for (i = 0; i < NUM_CARDS; i++) {
        if (deck[i].row!= -1 && deck[i].col!= -1) {
            return 0;
        }
    }
    return 1;
}

int main() {
    Card deck[NUM_CARDS];
    int choice, row, col, match = 0;

    initDeck(deck);
    shuffleDeck(deck);

    while (1) {
        printf("Enter your choice (row,col): ");
        scanf("%d,%d", &row, &col);
        flipCard(deck, row, col);

        if (checkMatch(deck)) {
            match = 1;
            break;
        }

        if (match == 0) {
            printf("Try again.\n");
            initDeck(deck);
            shuffleDeck(deck);
            match = 0;
        }
    }

    if (match) {
        printf("Congratulations! You won!\n");
    } else {
        printf("Sorry, you lost.\n");
    }

    return 0;
}