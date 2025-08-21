//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 5
#define MAX_NUMBERS 75

typedef struct {
    int value;
    int row;
    int col;
} BingoNumber;

void generateBingoCard(BingoNumber card[ROWS][COLS]) {
    srand(time(NULL));
    int count = 0;

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            do {
                card[i][j].value = rand() % 15 + 1;
            } while (card[i][j].value == 0);

            card[i][j].row = i;
            card[i][j].col = j;
            count++;
        }
    }

    printf("Generated %d unique numbers for the bingo card.\n", count);
}

void printBingoCard(BingoNumber card[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf(" %2d ", card[i][j].value);
        }
        printf("\n");
    }
}

int main() {
    BingoNumber bingoCard[ROWS][COLS];

    generateBingoCard(bingoCard);
    printBingoCard(bingoCard);

    return 0;
}