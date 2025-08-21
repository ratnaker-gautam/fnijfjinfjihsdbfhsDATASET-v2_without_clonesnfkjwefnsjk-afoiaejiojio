//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_ROWS 5
#define NUM_COLS 5
#define NUM_CARDS 100
#define NUM_BINGO_NUMBERS 25

typedef struct {
    int numbers[NUM_ROWS][NUM_COLS];
} Card;

void generate_card(Card* card) {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            card->numbers[i][j] = rand() % NUM_BINGO_NUMBERS + 1;
        }
    }
}

void print_card(Card* card) {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            printf("%d ", card->numbers[i][j]);
        }
        printf("\n");
    }
}

void check_bingo(Card* card, int number) {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            if (card->numbers[i][j] == number) {
                card->numbers[i][j] = -1;
            }
        }
    }
}

void print_winner(Card* card) {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            if (card->numbers[i][j] == -1) {
                printf("Bingo!\n");
                return;
            }
        }
    }
    printf("No winner.\n");
}

int main() {
    srand(time(NULL));

    Card cards[NUM_CARDS];
    for (int i = 0; i < NUM_CARDS; i++) {
        generate_card(&cards[i]);
    }

    int number;
    for (int i = 0; i < NUM_BINGO_NUMBERS; i++) {
        number = rand() % NUM_BINGO_NUMBERS + 1;
        for (int j = 0; j < NUM_CARDS; j++) {
            check_bingo(&cards[j], number);
        }
        print_winner(&cards[0]);
    }

    return 0;
}