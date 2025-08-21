//Falcon2-11B DATASET v1.0 Category: Memory Game ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct card {
    int value;
    bool revealed;
} card;

void shuffle_cards(card *cards, int num_cards) {
    for (int i = 0; i < num_cards; i++) {
        int j = rand() % (i + 1);
        card temp = cards[i];
        cards[i] = cards[j];
        cards[j] = temp;
    }
}

void print_cards(card *cards, int num_cards) {
    for (int i = 0; i < num_cards; i++) {
        if (cards[i].revealed) {
            printf("Revealed: %d\n", cards[i].value);
        } else {
            printf("Hidden: %d\n", cards[i].value);
        }
    }
}

void reveal_card(card *cards, int num_cards, int index) {
    cards[index].revealed = true;
    print_cards(cards, num_cards);
}

int main() {
    int num_cards = 4;
    card cards[num_cards];

    for (int i = 0; i < num_cards; i++) {
        cards[i].value = i + 1;
        cards[i].revealed = false;
    }

    shuffle_cards(cards, num_cards);

    printf("Shuffled cards:\n");
    print_cards(cards, num_cards);

    printf("Turn over card 1:\n");
    reveal_card(cards, num_cards, 0);

    printf("Turn over card 2:\n");
    reveal_card(cards, num_cards, 1);

    printf("Turn over card 3:\n");
    reveal_card(cards, num_cards, 2);

    printf("Turn over card 4:\n");
    reveal_card(cards, num_cards, 3);

    return 0;
}