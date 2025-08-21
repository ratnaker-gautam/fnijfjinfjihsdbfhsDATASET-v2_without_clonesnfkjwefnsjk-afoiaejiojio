//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 5
#define BINGO_NUMS 75

typedef struct {
    int num;
    int marked;
} BingoCell;

typedef struct {
    BingoCell cells[ROWS][COLS];
    int markedRows;
    int markedCols;
    int markedDiags;
} BingoCard;

void initCard(BingoCard *card) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            card->cells[i][j].num = (i * COLS) + j + 1 + rand() % BINGO_NUMS;
            card->cells[i][j].marked = 0;
        }
    }
    card->markedRows = 0;
    card->markedCols = 0;
    card->markedDiags = 0;
}

void printCard(BingoCard *card) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%3d ", card->cells[i][j].num);
        }
        printf("\n");
    }
    printf("\n");
}

int markNumber(BingoCard *card, int num) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (card->cells[i][j].num == num) {
                card->cells[i][j].marked = 1;
                // Check if row is marked
                int markedRow = 1;
                for (int k = 0; k < COLS; k++) {
                    markedRow &= card->cells[i][k].marked;
                }
                card->markedRows += markedRow;
                // Check if column is marked
                int markedCol = 1;
                for (int k = 0; k < ROWS; k++) {
                    markedCol &= card->cells[k][j].marked;
                }
                card->markedCols += markedCol;
                // Check if diagonal is marked
                int markedDiag1 = 1, markedDiag2 = 1;
                for (int k = 0; k < ROWS; k++) {
                    markedDiag1 &= card->cells[k][k].marked;
                    markedDiag2 &= card->cells[k][ROWS - k - 1].marked;
                }
                card->markedDiags += markedDiag1 + markedDiag2;
                return 1;
            }
        }
    }
    return 0;
}

int checkBingo(BingoCard *card) {
    return card->markedRows == ROWS || card->markedCols == COLS || card->markedDiags == 2;
}

int main() {
    srand(time(NULL));

    BingoCard card;
    initCard(&card);
    printCard(&card);

    int drawnNumbers[BINGO_NUMS] = {0};
    int numDrawn = 0;
    while (numDrawn < BINGO_NUMS) {
        int num = rand() % BINGO_NUMS + 1;
        if (drawnNumbers[num] == 0) {
            drawnNumbers[num] = 1;
            printf("Drawn number: %d\n", num);
            if (markNumber(&card, num)) {
                printCard(&card);
                if (checkBingo(&card)) {
                    printf("BINGO!\n");
                    break;
                }
            }
            numDrawn++;
        }
    }

    if (numDrawn == BINGO_NUMS) {
        printf("No bingo :(\n");
    }

    return 0;
}