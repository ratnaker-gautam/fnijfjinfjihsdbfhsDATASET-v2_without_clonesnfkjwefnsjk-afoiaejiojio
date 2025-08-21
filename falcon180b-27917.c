//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 4
#define COLS 4
#define NUM_CARDS 8
#define MAX_ATTEMPTS 3
#define DELAY 1000

typedef struct {
    int row;
    int col;
    char value;
} Card;

void init_cards(Card cards[NUM_CARDS]) {
    int i;
    for (i = 0; i < NUM_CARDS; i++) {
        cards[i].row = rand() % ROWS;
        cards[i].col = rand() % COLS;
        cards[i].value = rand() % 9 + 1;
    }
}

void print_cards(Card cards[NUM_CARDS]) {
    int i;
    for (i = 0; i < NUM_CARDS; i++) {
        printf("--");
    }
    printf("\n");
    for (i = 0; i < NUM_CARDS; i++) {
        printf("| ");
        if (cards[i].value == 0) {
            printf("   ");
        } else {
            printf("%d ", cards[i].value);
        }
    }
    printf("\n");
}

void flip_card(Card *card) {
    card->value = 0;
}

int check_match(Card card1, Card card2) {
    return card1.value == card2.value;
}

int main() {
    srand(time(NULL));

    Card cards[NUM_CARDS];
    init_cards(cards);

    int attempts = 0;
    while (attempts < MAX_ATTEMPTS) {
        int row1, col1, row2, col2;
        printf("Attempt %d:\n", attempts + 1);
        print_cards(cards);
        scanf("%d %d", &row1, &col1);
        scanf("%d %d", &row2, &col2);
        if (check_match(cards[row1 * COLS + col1], cards[row2 * COLS + col2])) {
            flip_card(&cards[row1 * COLS + col1]);
            flip_card(&cards[row2 * COLS + col2]);
        } else {
            attempts++;
            flip_card(&cards[row1 * COLS + col1]);
            flip_card(&cards[row2 * COLS + col2]);
        }
        usleep(DELAY);
    }

    printf("Congratulations! You completed the game in %d attempts.\n", attempts);

    return 0;
}