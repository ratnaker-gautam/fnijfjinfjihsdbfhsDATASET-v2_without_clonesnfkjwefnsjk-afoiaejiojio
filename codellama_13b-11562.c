//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: Linus Torvalds
/*
 * A Bingo Simulator in Linus Torvalds style
 *
 * (C) Copyright 2023 Linus Torvalds
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CARDS 5
#define MAX_NUM 75

struct card {
    int numbers[MAX_NUM];
    int card_number;
};

struct card cards[MAX_CARDS];

void init_cards(struct card *cards, int num_cards, int num_numbers) {
    int i, j;

    for (i = 0; i < num_cards; i++) {
        cards[i].card_number = i + 1;
        for (j = 0; j < num_numbers; j++) {
            cards[i].numbers[j] = j + 1;
        }
    }
}

void shuffle(int *array, int size) {
    int i, j;
    int tmp;

    for (i = 0; i < size; i++) {
        j = rand() % size;
        tmp = array[i];
        array[i] = array[j];
        array[j] = tmp;
    }
}

int main(int argc, char **argv) {
    int i, j;
    int num_cards = MAX_CARDS;
    int num_numbers = MAX_NUM;
    struct card *cards = malloc(num_cards * sizeof(struct card));

    if (cards == NULL) {
        fprintf(stderr, "Error: out of memory\n");
        return 1;
    }

    init_cards(cards, num_cards, num_numbers);

    srand(time(NULL));
    shuffle(cards, num_cards);

    for (i = 0; i < num_cards; i++) {
        printf("Card %d: ", cards[i].card_number);
        for (j = 0; j < num_numbers; j++) {
            printf("%d ", cards[i].numbers[j]);
        }
        printf("\n");
    }

    free(cards);

    return 0;
}