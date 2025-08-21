//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define BINGO_SIZE 5

typedef struct {
    int num;
    int mark;
} BingoCell;

typedef struct {
    BingoCell cells[BINGO_SIZE][BINGO_SIZE];
    int num_marked;
} BingoCard;

void init_card(BingoCard *card) {
    int i, j;
    for (i = 0; i < BINGO_SIZE; i++) {
        for (j = 0; j < BINGO_SIZE; j++) {
            card->cells[i][j].num = i * BINGO_SIZE + j + 1;
            card->cells[i][j].mark = 0;
        }
    }
    card->num_marked = 0;
}

void print_card(BingoCard *card) {
    int i, j;
    for (i = 0; i < BINGO_SIZE; i++) {
        for (j = 0; j < BINGO_SIZE; j++) {
            printf("%2d ", card->cells[i][j].num);
        }
        printf("\n");
    }
}

int mark_cell(BingoCard *card, int num) {
    int i, j;
    for (i = 0; i < BINGO_SIZE; i++) {
        for (j = 0; j < BINGO_SIZE; j++) {
            if (card->cells[i][j].num == num) {
                card->cells[i][j].mark = 1;
                card->num_marked++;
                return 1;
            }
        }
    }
    return 0;
}

int check_bingo(BingoCard *card) {
    int i, j;
    int row_count, col_count, diag_count;

    // Check rows
    for (i = 0; i < BINGO_SIZE; i++) {
        row_count = 0;
        for (j = 0; j < BINGO_SIZE; j++) {
            row_count += card->cells[i][j].mark;
        }
        if (row_count == BINGO_SIZE) {
            return 1;
        }
    }

    // Check columns
    for (i = 0; i < BINGO_SIZE; i++) {
        col_count = 0;
        for (j = 0; j < BINGO_SIZE; j++) {
            col_count += card->cells[j][i].mark;
        }
        if (col_count == BINGO_SIZE) {
            return 1;
        }
    }

    // Check diagonals
    diag_count = 0;
    for (i = 0; i < BINGO_SIZE; i++) {
        diag_count += card->cells[i][i].mark;
    }
    if (diag_count == BINGO_SIZE) {
        return 1;
    }

    diag_count = 0;
    for (i = 0; i < BINGO_SIZE; i++) {
        diag_count += card->cells[i][BINGO_SIZE - i - 1].mark;
    }
    if (diag_count == BINGO_SIZE) {
        return 1;
    }

    return 0;
}

int main() {
    BingoCard card;
    int num, i;
    int bingo = 0;

    srand(time(NULL));

    init_card(&card);
    print_card(&card);

    while (!bingo) {
        num = rand() % (BINGO_SIZE * BINGO_SIZE) + 1;
        printf("Number: %d\n", num);
        mark_cell(&card, num);
        print_card(&card);
        bingo = check_bingo(&card);
    }

    printf("Bingo!\n");

    return 0;
}