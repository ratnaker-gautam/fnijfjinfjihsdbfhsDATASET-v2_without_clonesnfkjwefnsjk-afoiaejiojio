//GEMINI-pro DATASET v1.0 Category: Poker Game ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_CARDS 52
#define NUM_SUITS 4
#define NUM_RANKS 13

char suits[NUM_SUITS] = {'C', 'D', 'H', 'S'};
char ranks[NUM_RANKS] = {'A', '2', '3', '4', '5', '6', '7', '8', '9', 'T', 'J', 'Q', 'K'};

struct card {
    char suit;
    char rank;
};

struct hand {
    struct card cards[5];
};

int compare_hands(struct hand *hand1, struct hand *hand2) {
    int i;

    for (i = 0; i < 5; i++) {
        if (hand1->cards[i].rank > hand2->cards[i].rank) {
            return 1;
        } else if (hand1->cards[i].rank < hand2->cards[i].rank) {
            return -1;
        }
    }

    return 0;
}

void print_hand(struct hand *hand) {
    int i;

    for (i = 0; i < 5; i++) {
        printf("%c%c ", hand->cards[i].suit, hand->cards[i].rank);
    }

    printf("\n");
}

int main() {
    struct hand hand1, hand2;
    int i, j;

    srand(time(NULL));

    for (i = 0; i < 5; i++) {
        hand1.cards[i].suit = suits[rand() % NUM_SUITS];
        hand1.cards[i].rank = ranks[rand() % NUM_RANKS];
    }

    for (i = 0; i < 5; i++) {
        hand2.cards[i].suit = suits[rand() % NUM_SUITS];
        hand2.cards[i].rank = ranks[rand() % NUM_RANKS];
    }

    printf("Hand 1: ");
    print_hand(&hand1);

    printf("Hand 2: ");
    print_hand(&hand2);

    j = compare_hands(&hand1, &hand2);

    if (j == 1) {
        printf("Hand 1 wins.\n");
    } else if (j == -1) {
        printf("Hand 2 wins.\n");
    } else {
        printf("Tie.\n");
    }

    return 0;
}