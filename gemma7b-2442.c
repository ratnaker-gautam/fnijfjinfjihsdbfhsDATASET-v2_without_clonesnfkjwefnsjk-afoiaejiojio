//Gemma-7B DATASET v1.0 Category: Poker Game ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARDS 52

typedef struct Card {
    int number;
    char suit;
} Card;

void deal_cards(Card *cards, int num_cards) {
    srand(time(NULL));
    for (int i = 0; i < num_cards; i++) {
        cards[i].number = rand() % MAX_CARDS + 1;
        cards[i].suit = 'H' + rand() % 4;
    }
}

int compare_cards(Card *card1, Card *card2) {
    if (card1->number > card2->number) {
        return 1;
    } else if (card1->number < card2->number) {
        return -1;
    } else {
        return 0;
    }
}

int main() {
    Card cards[5];
    deal_cards(cards, 5);

    for (int i = 0; i < 5; i++) {
        printf("%d %c ", cards[i].number, cards[i].suit);
    }

    printf("\n");

    int winner = compare_cards(&cards[0], &cards[2]);

    if (winner == 1) {
        printf("Player 1 won!");
    } else if (winner == -1) {
        printf("Player 2 won!");
    } else {
        printf("It's a draw!");
    }

    return 0;
}