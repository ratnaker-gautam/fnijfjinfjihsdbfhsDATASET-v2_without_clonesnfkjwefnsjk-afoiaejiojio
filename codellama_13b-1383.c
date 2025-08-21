//Code Llama-13B DATASET v1.0 Category: Memory Game ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <stdbool.h>

#define NUM_CARDS 8
#define NUM_ROUNDS 5

struct card {
    char suit;
    int value;
};

void print_card(struct card card) {
    printf("%c%d ", card.suit, card.value);
}

bool is_match(struct card card1, struct card card2) {
    return card1.suit == card2.suit || card1.value == card2.value;
}

int main() {
    srand(time(NULL));

    struct card deck[NUM_CARDS];
    for (int i = 0; i < NUM_CARDS; i++) {
        deck[i].suit = "CDHS"[rand() % 4];
        deck[i].value = rand() % 13 + 1;
    }

    bool is_game_over = false;
    int round = 1;
    while (!is_game_over && round <= NUM_ROUNDS) {
        printf("Round %d:\n", round);
        for (int i = 0; i < NUM_CARDS; i++) {
            print_card(deck[i]);
        }
        printf("\n");

        char input[10];
        scanf("%s", input);
        int index1 = atoi(input) - 1;
        if (index1 < 0 || index1 >= NUM_CARDS) {
            printf("Invalid input. Try again.\n");
            continue;
        }

        scanf("%s", input);
        int index2 = atoi(input) - 1;
        if (index2 < 0 || index2 >= NUM_CARDS) {
            printf("Invalid input. Try again.\n");
            continue;
        }

        if (is_match(deck[index1], deck[index2])) {
            printf("You found a match!\n");
            deck[index1].value = 0;
            deck[index2].value = 0;
        } else {
            printf("Sorry, try again.\n");
        }

        round++;
        is_game_over = true;
        for (int i = 0; i < NUM_CARDS; i++) {
            if (deck[i].value != 0) {
                is_game_over = false;
                break;
            }
        }
    }

    printf("Game over! You matched all cards.\n");

    return 0;
}