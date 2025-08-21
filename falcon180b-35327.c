//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARDS 20

struct card {
    char *value;
    int is_match;
};

struct board {
    struct card cards[NUM_CARDS];
};

void init_board(struct board *board) {
    int i;
    for (i = 0; i < NUM_CARDS; i++) {
        board->cards[i].value = (char *)malloc(10 * sizeof(char));
        sprintf(board->cards[i].value, "%d", i + 1);
        board->cards[i].is_match = 0;
    }
}

void shuffle_board(struct board *board) {
    int i, j;
    for (i = 0; i < NUM_CARDS; i++) {
        j = rand() % NUM_CARDS;
        struct card temp = board->cards[i];
        board->cards[i] = board->cards[j];
        board->cards[j] = temp;
    }
}

int match_cards(struct board *board, int card1, int card2) {
    return!strcmp(board->cards[card1].value, board->cards[card2].value);
}

void flip_card(struct board *board, int card) {
    board->cards[card].is_match =!board->cards[card].is_match;
}

void print_board(struct board *board) {
    int i;
    for (i = 0; i < NUM_CARDS; i++) {
        printf("%s ", board->cards[i].value);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    struct board board;
    init_board(&board);
    shuffle_board(&board);

    int num_matches = 0;
    int num_attempts = 0;

    while (num_matches < NUM_CARDS) {
        print_board(&board);
        int card1, card2;
        scanf("%d %d", &card1, &card2);

        if (card1 >= 0 && card1 < NUM_CARDS && card2 >= 0 && card2 < NUM_CARDS) {
            if (match_cards(&board, card1, card2)) {
                flip_card(&board, card1);
                flip_card(&board, card2);
                num_matches++;
            } else {
                flip_card(&board, card1);
                flip_card(&board, card2);
            }
            num_attempts++;
        } else {
            printf("Invalid selection.\n");
        }
    }

    printf("Congratulations! You completed the game in %d attempts.\n", num_attempts);

    return 0;
}