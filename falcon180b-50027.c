//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 4
#define COLS 4
#define TOTAL_CARDS 16

void init_cards(char cards[ROWS][COLS], int num_cards) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            cards[i][j] = 'X';
        }
    }
    for (i = 0; i < num_cards; i++) {
        int row, col;
        do {
            row = rand() % ROWS;
            col = rand() % COLS;
        } while (cards[row][col]!= 'X');
        cards[row][col] = '1' + i;
    }
}

void print_cards(char cards[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%c ", cards[i][j]);
        }
        printf("\n");
    }
}

void shuffle_cards(char cards[ROWS][COLS]) {
    int i, j, temp;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS - 1; j++) {
            temp = cards[i][j];
            cards[i][j] = cards[i][j + 1];
            cards[i][j + 1] = temp;
        }
    }
}

int main() {
    srand(time(NULL));
    char cards[ROWS][COLS];
    init_cards(cards, TOTAL_CARDS);
    printf("Initial cards:\n");
    print_cards(cards);
    shuffle_cards(cards);
    printf("Shuffled cards:\n");
    print_cards(cards);
    return 0;
}