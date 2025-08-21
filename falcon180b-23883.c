//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 4
#define COLS 4
#define TOTAL_CARDS 8
#define MAX_TRIES 5

typedef struct {
    int row;
    int col;
    char value;
    int matched;
} Card;

void createDeck(Card deck[TOTAL_CARDS]) {
    int i;
    for (i = 0; i < TOTAL_CARDS; i++) {
        deck[i].row = i / COLS;
        deck[i].col = i % COLS;
        deck[i].value = i + 1;
        deck[i].matched = 0;
    }
}

void shuffleDeck(Card deck[TOTAL_CARDS]) {
    int i, j, tempRow, tempCol;
    for (i = 0; i < TOTAL_CARDS; i++) {
        tempRow = deck[i].row;
        tempCol = deck[i].col;
        deck[i].row = rand() % ROWS;
        deck[i].col = rand() % COLS;
        while (deck[(deck[i].row * COLS) + deck[i].col].matched) {
            deck[i].row = rand() % ROWS;
            deck[i].col = rand() % COLS;
        }
        deck[(tempRow * COLS) + tempCol] = deck[i];
    }
}

void printDeck(Card deck[TOTAL_CARDS]) {
    int i;
    for (i = 0; i < TOTAL_CARDS; i++) {
        printf(" %c ", deck[i].value);
    }
    printf("\n");
}

void flipCard(Card deck[TOTAL_CARDS], int row, int col) {
    int index = (row * COLS) + col;
    if (deck[index].matched) {
        return;
    }
    deck[index].matched = 1;
    if (row == deck[index].row && col == deck[index].col) {
        printf("Match! ");
        deck[index].value = '*';
    } else {
        printf("Missed. ");
    }
}

int main() {
    Card deck[TOTAL_CARDS];
    int tries = 0;
    int matches = 0;
    int i, j;

    srand(time(NULL));

    createDeck(deck);
    shuffleDeck(deck);

    while (matches < TOTAL_CARDS && tries < MAX_TRIES) {
        printDeck(deck);
        printf("Tries left: %d\n", MAX_TRIES - tries);
        scanf("%d %d", &i, &j);
        flipCard(deck, i - 1, j - 1);
        tries++;
    }

    if (matches == TOTAL_CARDS) {
        printf("You win! ");
    } else {
        printf("You lose. ");
    }

    return 0;
}