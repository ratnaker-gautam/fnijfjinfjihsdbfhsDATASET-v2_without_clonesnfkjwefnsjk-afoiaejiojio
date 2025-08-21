//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARDS 100
#define MAX_PLAYERS 10
#define MAX_NUMBERS 75

typedef struct {
    int value;
    char name[20];
} card_t;

void generate_card(card_t *card) {
    card->value = rand() % 15 + 1;
    sprintf(card->name, "%d", card->value);
}

void print_card(card_t card) {
    printf("%s - %d\n", card.name, card.value);
}

void generate_cards(card_t cards[MAX_CARDS]) {
    for (int i = 0; i < MAX_CARDS; i++) {
        generate_card(&cards[i]);
    }
}

void shuffle_cards(card_t cards[MAX_CARDS]) {
    for (int i = 0; i < MAX_CARDS; i++) {
        int j = rand() % MAX_CARDS;
        card_t temp = cards[i];
        cards[i] = cards[j];
        cards[j] = temp;
    }
}

void print_cards(card_t cards[MAX_CARDS]) {
    for (int i = 0; i < MAX_CARDS; i++) {
        print_card(cards[i]);
    }
}

int compare_cards(card_t card1, card_t card2) {
    return card1.value - card2.value;
}

void sort_cards(card_t cards[MAX_CARDS]) {
    qsort(cards, MAX_CARDS, sizeof(card_t), compare_cards);
}

void print_bingo_card(card_t card[5][5]) {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            print_card(card[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(0));

    card_t cards[MAX_CARDS];
    generate_cards(cards);
    shuffle_cards(cards);

    card_t bingo_card[5][5];
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            bingo_card[i][j] = cards[i * 5 + j];
        }
    }

    print_bingo_card(bingo_card);

    return 0;
}