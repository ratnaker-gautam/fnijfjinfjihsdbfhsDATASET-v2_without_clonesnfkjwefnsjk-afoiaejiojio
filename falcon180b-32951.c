//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 5
#define MAX_COLS 5
#define MAX_CARDS 25

typedef struct {
    char row;
    char col;
    char value;
} Card;

void print_card(Card card) {
    printf("Row %c, Column %c, Value %c\n", card.row, card.col, card.value);
}

void generate_card(Card *card) {
    char row, col;
    char value;

    do {
        row = rand() % MAX_ROWS + 'A';
        col = rand() % MAX_COLS + '1';
        value = rand() % 16 + 'A';
    } while (isupper(row) && isupper(col) && isupper(value));

    card->row = row;
    card->col = col;
    card->value = value;
}

int main() {
    srand(time(NULL));

    Card bingo_card[MAX_CARDS];
    int num_cards = 0;

    printf("Welcome to Sherlock Holmes' BINGO!\n\n");

    while (num_cards < MAX_CARDS) {
        Card card;
        generate_card(&card);
        printf("New card: ");
        print_card(card);
        if (num_cards >= MAX_ROWS * MAX_COLS) {
            printf("Sorry, no more cards can be generated.\n");
            break;
        }
        for (int i = 0; i < num_cards; i++) {
            if (bingo_card[i].row == card.row && bingo_card[i].col == card.col) {
                printf("Duplicate card! Generating a new one...\n");
                i--;
                continue;
            }
        }
        bingo_card[num_cards++] = card;
    }

    printf("\nYour BINGO card:\n");
    for (int i = 0; i < num_cards; i++) {
        print_card(bingo_card[i]);
    }

    return 0;
}