//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 4
#define COLS 5
#define NUM_CARDS (ROWS * COLS)
#define MAX_TRIES 10

typedef enum {
    EMPTY = 0,
    HIDDEN = 1,
    REVEALED = 2
} CardState;

typedef struct {
    int value;
    CardState state;
} Card;

Card deck[NUM_CARDS];
int num_tries;

void init_deck() {
    int i;
    srand(time(NULL));
    for (i = 0; i < NUM_CARDS; i++) {
        deck[i].value = rand() % 13 + 1;
        deck[i].state = HIDDEN;
    }
}

void print_deck() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (deck[i * COLS + j].state == REVEALED) {
                printf("%d ", deck[i * COLS + j].value);
            } else {
                printf("X ");
            }
        }
        printf("\n");
    }
}

int reveal_card(int row, int col) {
    if (row >= 0 && row < ROWS && col >= 0 && col < COLS && deck[row * COLS + col].state == HIDDEN) {
        deck[row * COLS + col].state = REVEALED;
        num_tries++;
        return 1;
    }
    return 0;
}

int check_match(int card1, int card2) {
    return card1 == card2;
}

int main() {
    int i, j, k;
    init_deck();
    print_deck();

    while (num_tries < MAX_TRIES) {
        printf("Enter the coordinates of the first card: ");
        scanf("%d%d", &i, &j);
        if (reveal_card(i, j)) {
            printf("Enter the coordinates of the second card: ");
            scanf("%d%d", &k, &j);
            if (reveal_card(k, j) && check_match(deck[i * COLS + j].value, deck[k * COLS + j].value)) {
                printf("Match!\n");
            } else {
                printf("Mismatch.\n");
                deck[i * COLS + j].state = HIDDEN;
                deck[k * COLS + j].state = HIDDEN;
                num_tries--;
            }
        }
    }

    printf("Game over. You made %d tries.\n", num_tries);

    return 0;
}