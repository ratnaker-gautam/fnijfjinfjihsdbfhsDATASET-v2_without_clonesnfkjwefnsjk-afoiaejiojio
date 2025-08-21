//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 5
#define MAX_CARDS 24

typedef struct {
    int row;
    int col;
} Card;

void init_cards(Card cards[MAX_CARDS]) {
    int i;
    for (i = 0; i < MAX_CARDS; i++) {
        cards[i].row = -1;
        cards[i].col = -1;
    }
}

void print_card(Card card) {
    printf("(%d,%d)\n", card.row, card.col);
}

void print_cards(Card cards[MAX_CARDS]) {
    int i;
    for (i = 0; i < MAX_CARDS; i++) {
        if (cards[i].row!= -1 && cards[i].col!= -1) {
            print_card(cards[i]);
        }
    }
}

void generate_card(Card *card) {
    int row, col;
    do {
        row = rand() % ROWS;
        col = rand() % COLS;
    } while (row == 0 || col == 0);
    *card = (Card) {.row = row,.col = col };
}

int main() {
    srand(time(NULL));
    Card cards[MAX_CARDS];
    init_cards(cards);
    int num_cards = 0;
    while (num_cards < MAX_CARDS) {
        Card card;
        generate_card(&card);
        if (card.row >= 0 && card.col >= 0) {
            cards[num_cards++] = card;
        }
    }
    print_cards(cards);
    return 0;
}