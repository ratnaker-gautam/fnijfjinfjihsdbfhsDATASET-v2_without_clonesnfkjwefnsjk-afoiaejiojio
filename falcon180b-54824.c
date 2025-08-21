//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 5
#define MAX_COLS 5
#define MAX_CARDS 25

typedef struct {
    int row;
    int col;
} Card;

void generateCard(Card *card) {
    card->row = rand() % MAX_ROWS;
    card->col = rand() % MAX_COLS;
}

void printCard(Card card) {
    printf("(%d, %d)\n", card.row, card.col);
}

int main() {
    srand(time(NULL));

    Card bingoCard[MAX_ROWS][MAX_COLS];
    for (int i = 0; i < MAX_ROWS; ++i) {
        for (int j = 0; j < MAX_COLS; ++j) {
            generateCard(&bingoCard[i][j]);
        }
    }

    int numCards = 0;
    while (numCards < MAX_CARDS) {
        int row = rand() % MAX_ROWS;
        int col = rand() % MAX_COLS;
        if (bingoCard[row][col].row == -1 && bingoCard[row][col].col == -1) {
            bingoCard[row][col].row = row;
            bingoCard[row][col].col = col;
            ++numCards;
        }
    }

    printf("Bingo Card:\n");
    for (int i = 0; i < MAX_ROWS; ++i) {
        for (int j = 0; j < MAX_COLS; ++j) {
            printCard(bingoCard[i][j]);
        }
        printf("\n");
    }

    return 0;
}