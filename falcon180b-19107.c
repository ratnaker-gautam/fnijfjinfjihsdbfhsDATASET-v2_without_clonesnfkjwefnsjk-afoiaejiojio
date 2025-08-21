//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARDS 8
#define NUM_ROWS 4
#define NUM_COLS 2

void init_deck(char deck[][NUM_COLS]) {
    int i, j;
    for (i = 0; i < NUM_ROWS; i++) {
        for (j = 0; j < NUM_COLS; j++) {
            deck[i][j] = 'X';
        }
    }
}

void shuffle_deck(char deck[][NUM_COLS]) {
    int i, j, k;
    for (i = 0; i < NUM_ROWS; i++) {
        for (j = 0; j < NUM_COLS - 1; j++) {
            k = rand() % (NUM_ROWS * NUM_COLS);
            char temp = deck[i][j];
            deck[i][j] = deck[k / NUM_COLS][k % NUM_COLS];
            deck[k / NUM_COLS][k % NUM_COLS] = temp;
        }
    }
}

int match_cards(char deck[][NUM_COLS], int row1, int col1, int row2, int col2) {
    if (deck[row1][col1] == deck[row2][col2]) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    srand(time(NULL));
    char deck[NUM_ROWS][NUM_COLS];
    init_deck(deck);
    shuffle_deck(deck);

    int num_matches = 0;
    int total_attempts = 0;

    while (num_matches < NUM_CARDS) {
        int row1, col1, row2, col2;
        do {
            row1 = rand() % NUM_ROWS;
            col1 = rand() % NUM_COLS;
        } while (deck[row1][col1] == 'X');

        do {
            row2 = rand() % NUM_ROWS;
            col2 = rand() % NUM_COLS;
        } while (deck[row2][col2] == 'X');

        int match = match_cards(deck, row1, col1, row2, col2);
        if (match) {
            num_matches++;
        } else {
            total_attempts++;
            deck[row2][col2] = 'X';
            deck[row1][col1] = 'X';
        }
    }

    printf("You matched all the cards in %d attempts.\n", total_attempts);

    return 0;
}