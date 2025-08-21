//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROWS 5
#define NUM_COLS 5
#define NUM_BINGO_CARDS 10
#define NUM_BALLS 75
#define NUM_CARDS_PER_ROW 2

typedef struct {
    int row;
    int col;
} Cell;

typedef struct {
    Cell cells[NUM_ROWS][NUM_COLS];
} BingoCard;

void generateCard(BingoCard *card) {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            int num = rand() % NUM_BINGO_CARDS + 1;
            card->cells[i][j].row = i;
            card->cells[i][j].col = j;
        }
    }
}

void printCard(BingoCard card) {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            printf("%d ", card.cells[i][j].row * NUM_COLS + card.cells[i][j].col + 1);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    BingoCard cards[NUM_BINGO_CARDS];
    for (int i = 0; i < NUM_BINGO_CARDS; i++) {
        generateCard(&cards[i]);
    }

    int balls[NUM_BALLS];
    for (int i = 0; i < NUM_BALLS; i++) {
        int num = rand() % NUM_BINGO_CARDS + 1;
        balls[i] = num;
    }

    int numCardsWon = 0;
    for (int i = 0; i < NUM_BALLS; i++) {
        for (int j = 0; j < NUM_BINGO_CARDS; j++) {
            BingoCard card = cards[j];
            for (int k = 0; k < NUM_ROWS * NUM_COLS; k++) {
                if (balls[i] == card.cells[k / NUM_COLS][k % NUM_COLS].row * NUM_COLS + card.cells[k / NUM_COLS][k % NUM_COLS].col + 1) {
                    numCardsWon++;
                    break;
                }
            }
        }
    }

    printf("Number of bingo cards won: %d\n", numCardsWon);

    return 0;
}