//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BINGO_CARDS 100
#define NUM_BINGO_CELLS 25

typedef struct {
    int numbers[NUM_BINGO_CELLS];
    int marked[NUM_BINGO_CELLS];
} BingoCard;

void generate_bingo_cards(BingoCard cards[NUM_BINGO_CARDS]) {
    for (int i = 0; i < NUM_BINGO_CARDS; i++) {
        for (int j = 0; j < NUM_BINGO_CELLS; j++) {
            cards[i].numbers[j] = rand() % 75 + 1;
            cards[i].marked[j] = 0;
        }
    }
}

void print_bingo_cards(BingoCard cards[NUM_BINGO_CARDS]) {
    for (int i = 0; i < NUM_BINGO_CARDS; i++) {
        for (int j = 0; j < NUM_BINGO_CELLS; j++) {
            printf("%2d ", cards[i].numbers[j]);
        }
        printf("\n");
    }
}

void mark_bingo_card(BingoCard* card, int number) {
    for (int i = 0; i < NUM_BINGO_CELLS; i++) {
        if (card->numbers[i] == number) {
            card->marked[i] = 1;
        }
    }
}

void check_for_bingo(BingoCard* card) {
    for (int i = 0; i < NUM_BINGO_CELLS; i++) {
        if (card->marked[i] == 0) {
            return;
        }
    }
    printf("BINGO! You win!\n");
}

int main() {
    BingoCard cards[NUM_BINGO_CARDS];
    generate_bingo_cards(cards);
    print_bingo_cards(cards);
    int number = 1;
    while (1) {
        printf("Number: %d\n", number);
        for (int i = 0; i < NUM_BINGO_CARDS; i++) {
            mark_bingo_card(&cards[i], number);
            check_for_bingo(&cards[i]);
        }
        number++;
    }
    return 0;
}