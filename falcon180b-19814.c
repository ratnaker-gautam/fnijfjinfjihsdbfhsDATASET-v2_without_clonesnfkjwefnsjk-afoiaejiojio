//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 5
#define NUM_BINGO_CARDS 10

void generate_random_card(int card[ROWS][COLS]) {
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            card[i][j] = rand() % 15 + 1;
        }
    }
}

void print_bingo_card(int card[ROWS][COLS]) {
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            printf("%d ", card[i][j]);
        }
        printf("\n");
    }
}

void generate_bingo_cards(int cards[NUM_BINGO_CARDS][ROWS][COLS]) {
    for (int i = 0; i < NUM_BINGO_CARDS; ++i) {
        generate_random_card(cards[i]);
    }
}

void simulate_bingo_game(int cards[NUM_BINGO_CARDS][ROWS][COLS], int numbers[75]) {
    for (int i = 0; i < 75; ++i) {
        int card_index = rand() % NUM_BINGO_CARDS;
        int row = rand() % ROWS;
        int col = rand() % COLS;

        while (cards[card_index][row][col]!= numbers[i]) {
            row = rand() % ROWS;
            col = rand() % COLS;
        }

        cards[card_index][row][col] = 0;
    }
}

void print_bingo_cards(int cards[NUM_BINGO_CARDS][ROWS][COLS]) {
    for (int i = 0; i < NUM_BINGO_CARDS; ++i) {
        printf("Card %d:\n", i + 1);
        print_bingo_card(cards[i]);
    }
}

int main() {
    srand(time(NULL));

    int cards[NUM_BINGO_CARDS][ROWS][COLS];
    generate_bingo_cards(cards);

    int numbers[75];
    for (int i = 1; i <= 75; ++i) {
        numbers[i - 1] = i;
    }

    simulate_bingo_game(cards, numbers);

    printf("Bingo cards after the game:\n");
    print_bingo_cards(cards);

    return 0;
}