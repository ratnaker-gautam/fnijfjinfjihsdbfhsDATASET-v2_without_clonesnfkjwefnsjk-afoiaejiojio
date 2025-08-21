//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BINGO_CARDS 3
#define NUM_BINGO_CELLS 25
#define NUM_BINGO_CALLS 75

typedef struct {
    int cells[NUM_BINGO_CELLS];
} BingoCard;

void generate_bingo_cards(BingoCard cards[NUM_BINGO_CARDS]) {
    for (int i = 0; i < NUM_BINGO_CARDS; i++) {
        for (int j = 0; j < NUM_BINGO_CELLS; j++) {
            cards[i].cells[j] = j + 1;
        }
    }
}

void generate_bingo_calls(int calls[NUM_BINGO_CALLS]) {
    for (int i = 0; i < NUM_BINGO_CALLS; i++) {
        calls[i] = rand() % NUM_BINGO_CELLS + 1;
    }
}

void play_bingo(BingoCard cards[NUM_BINGO_CARDS], int calls[NUM_BINGO_CALLS]) {
    for (int i = 0; i < NUM_BINGO_CALLS; i++) {
        for (int j = 0; j < NUM_BINGO_CARDS; j++) {
            for (int k = 0; k < NUM_BINGO_CELLS; k++) {
                if (cards[j].cells[k] == calls[i]) {
                    cards[j].cells[k] = 0;
                }
            }
        }
    }
}

void print_bingo_cards(BingoCard cards[NUM_BINGO_CARDS]) {
    for (int i = 0; i < NUM_BINGO_CARDS; i++) {
        for (int j = 0; j < NUM_BINGO_CELLS; j++) {
            printf("%d ", cards[i].cells[j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    BingoCard cards[NUM_BINGO_CARDS];
    generate_bingo_cards(cards);
    int calls[NUM_BINGO_CALLS];
    generate_bingo_calls(calls);
    play_bingo(cards, calls);
    print_bingo_cards(cards);
    return 0;
}