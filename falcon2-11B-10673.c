//Falcon2-11B DATASET v1.0 Category: Memory Game ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARDS 52

typedef struct {
    int value;
    int hidden;
} Card;

typedef struct {
    Card cards[MAX_CARDS];
    int num_cards;
    int matches;
    int turns;
} Game;

int main(int argc, char** argv) {
    srand(time(NULL));
    Game game;

    for (int i = 0; i < MAX_CARDS; i++) {
        game.cards[i].value = rand() % 52 + 1;
        game.cards[i].hidden = 1;
    }

    game.num_cards = MAX_CARDS;
    game.matches = 0;
    game.turns = 0;

    while (game.matches < MAX_CARDS) {
        printf("Turn %d\n", game.turns);
        printf("Cards left: %d\n", game.num_cards);

        for (int i = 0; i < game.num_cards; i++) {
            if (game.cards[i].hidden) {
                printf("%d ", game.cards[i].value);
            }
        }
        printf("\n");

        int card1, card2;
        do {
            card1 = rand() % game.num_cards;
            card2 = rand() % game.num_cards;
        } while (card1 == card2);

        if (game.cards[card1].value == game.cards[card2].value) {
            game.matches++;
            printf("Match!\n");
            game.cards[card1].hidden = 0;
            game.cards[card2].hidden = 0;
            game.num_cards--;
        } else {
            game.turns++;
            printf("No match. Try again.\n");
        }
    }

    printf("Game over!\n");
    printf("Matches: %d\n", game.matches);

    return 0;
}