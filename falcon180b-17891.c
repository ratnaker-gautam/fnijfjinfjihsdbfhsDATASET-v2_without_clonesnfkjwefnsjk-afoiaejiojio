//Falcon-180B DATASET v1.0 Category: Poker Game ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_CARDS 52

struct card {
    char suit[8];
    char value[8];
};

void init_deck(struct card deck[NUM_CARDS]) {
    int i;
    for (i = 0; i < NUM_CARDS; i++) {
        strcpy(deck[i].suit, "Clubs");
        strcpy(deck[i].value, "Ace");
    }
}

void shuffle_deck(struct card deck[NUM_CARDS]) {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < NUM_CARDS; i++) {
        j = rand() % NUM_CARDS;
        struct card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void deal_card(struct card deck[NUM_CARDS], int card_index) {
    printf("Dealing card %d: %s of %s\n", card_index + 1, deck[card_index].value, deck[card_index].suit);
}

int compare_cards(struct card card1, struct card card2) {
    int value1 = atoi(card1.value);
    int value2 = atoi(card2.value);
    if (value1 > value2) {
        return 1;
    } else if (value1 < value2) {
        return -1;
    } else {
        return 0;
    }
}

int main() {
    struct card deck[NUM_CARDS];
    init_deck(deck);
    shuffle_deck(deck);

    int num_players = 2;
    int num_rounds = 3;

    int i, j, k;
    for (i = 0; i < num_rounds; i++) {
        printf("Round %d\n", i + 1);
        for (j = 0; j < num_players; j++) {
            deal_card(deck, j);
        }
        for (j = 0; j < num_players; j++) {
            for (k = j + 1; k < num_players; k++) {
                int result = compare_cards(deck[j], deck[k]);
                if (result == 1) {
                    printf("Player %d wins!\n", j + 1);
                    break;
                } else if (result == -1) {
                    printf("Player %d loses.\n", k + 1);
                    break;
                }
            }
        }
    }

    return 0;
}