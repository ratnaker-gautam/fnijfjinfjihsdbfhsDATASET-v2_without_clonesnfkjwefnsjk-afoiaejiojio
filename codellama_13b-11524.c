//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define BINGO_ROWS 5
#define BINGO_COLS 5
#define BINGO_CELLS (BINGO_ROWS * BINGO_COLS)
#define BINGO_MIN 1
#define BINGO_MAX 75

typedef struct {
    int row;
    int col;
} BingoCell;

typedef struct {
    int number;
    BingoCell cell;
} BingoCard;

void generateBingoNumbers(int numbers[], int min, int max) {
    srand(time(NULL));
    for (int i = 0; i < BINGO_CELLS; i++) {
        numbers[i] = (rand() % (max - min + 1)) + min;
    }
}

void printBingoCard(BingoCard card[], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d ", card[i * cols + j].number);
        }
        printf("\n");
    }
}

void checkBingo(BingoCard card[], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (card[i * cols + j].number == 0) {
                printf("BINGO!\n");
                return;
            }
        }
    }
}

int main() {
    int bingoNumbers[BINGO_CELLS];
    generateBingoNumbers(bingoNumbers, BINGO_MIN, BINGO_MAX);

    BingoCard bingoCards[BINGO_ROWS][BINGO_COLS];
    for (int i = 0; i < BINGO_ROWS; i++) {
        for (int j = 0; j < BINGO_COLS; j++) {
            bingoCards[i][j].number = bingoNumbers[i * BINGO_COLS + j];
            bingoCards[i][j].cell.row = i;
            bingoCards[i][j].cell.col = j;
        }
    }

    printBingoCard(bingoCards, BINGO_ROWS, BINGO_COLS);

    int input;
    while (scanf("%d", &input) != EOF) {
        for (int i = 0; i < BINGO_ROWS; i++) {
            for (int j = 0; j < BINGO_COLS; j++) {
                if (bingoCards[i][j].number == input) {
                    bingoCards[i][j].number = 0;
                    checkBingo(bingoCards, BINGO_ROWS, BINGO_COLS);
                }
            }
        }
    }

    return 0;
}