//Falcon2-11B DATASET v1.0 Category: Memory Game ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <stdbool.h>

typedef struct {
    char card[2];
    char hidden[2];
} Card;

int main() {
    srand(time(0));
    int num_cards = 8;
    Card cards[num_cards];
    int turns = 0;
    int score = 0;
    int win_turns = 0;
    int lose_turns = 0;
    int i, j;
    bool game_over = false;

    printf("Welcome to the Memory Game!\n");
    printf("You have %d cards to match.\n", num_cards);
    printf("Each card has a pair.\n");
    printf("To win, match all pairs in the fewest turns.\n");
    printf("To lose, make a mistake in the fewest turns.\n");

    for (i = 0; i < num_cards; i++) {
        sprintf(cards[i].card, "XX");
        sprintf(cards[i].hidden, "XX");
    }

    while (!game_over) {
        for (i = 0; i < num_cards; i++) {
            if (strcmp(cards[i].card, "XX") == 0) {
                int x = rand() % 2;
                int y = rand() % 2;
                strcpy(cards[i].hidden, "XX");
                strcpy(cards[i].card, (char *)malloc(2 * sizeof(char)));
                strcpy(cards[i].card, &x);
                strcpy(cards[i].card, &y);
                printf("%s %s\n", cards[i].card, cards[i].hidden);
            }
        }

        printf("Turn %d:\n", ++turns);
        for (i = 0; i < num_cards; i++) {
            printf("%s %s\n", cards[i].card, cards[i].hidden);
        }
        printf("\n");

        if (strcmp(cards[0].hidden, cards[1].hidden) == 0) {
            strcpy(cards[0].card, cards[1].card);
            strcpy(cards[1].hidden, cards[1].card);
            printf("Match!\n");
            score++;
        } else if (strcmp(cards[0].hidden, cards[2].hidden) == 0) {
            strcpy(cards[0].card, cards[2].card);
            strcpy(cards[2].hidden, cards[2].card);
            printf("Match!\n");
            score++;
        } else if (strcmp(cards[0].hidden, cards[3].hidden) == 0) {
            strcpy(cards[0].card, cards[3].card);
            strcpy(cards[3].hidden, cards[3].card);
            printf("Match!\n");
            score++;
        } else if (strcmp(cards[0].hidden, cards[4].hidden) == 0) {
            strcpy(cards[0].card, cards[4].card);
            strcpy(cards[4].hidden, cards[4].card);
            printf("Match!\n");
            score++;
        } else if (strcmp(cards[0].hidden, cards[5].hidden) == 0) {
            strcpy(cards[0].card, cards[5].card);
            strcpy(cards[5].hidden, cards[5].card);
            printf("Match!\n");
            score++;
        } else if (strcmp(cards[0].hidden, cards[6].hidden) == 0) {
            strcpy(cards[0].card, cards[6].card);
            strcpy(cards[6].hidden, cards[6].card);
            printf("Match!\n");
            score++;
        } else if (strcmp(cards[0].hidden, cards[7].hidden) == 0) {
            strcpy(cards[0].card, cards[7].card);
            strcpy(cards[7].hidden, cards[7].card);
            printf("Match!\n");
            score++;
        } else {
            printf("Wrong card!\n");
            lose_turns++;
        }

        if (score == num_cards) {
            printf("Congratulations! You won in %d turns!\n", turns);
            game_over = true;
            win_turns = turns;
        } else if (lose_turns == num_cards) {
            printf("Sorry, you lost in %d turns!\n", turns);
            game_over = true;
            lose_turns = turns;
        }
    }

    printf("Score: %d\n", score);
    printf("Won in: %d turns\n", win_turns);
    printf("Lost in: %d turns\n", lose_turns);
    return 0;
}