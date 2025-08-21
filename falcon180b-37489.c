//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 5
#define MAX_COLS 5
#define MAX_NUMBERS 75

typedef struct {
    int row;
    int col;
} BingoCell;

typedef struct {
    BingoCell cells[MAX_ROWS][MAX_COLS];
    int num_cells_filled;
} BingoCard;

void generate_card(BingoCard *card) {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            card->cells[i][j].row = i;
            card->cells[i][j].col = j;
        }
    }
    srand(time(NULL));
    for (i = 0; i < MAX_NUMBERS; i++) {
        int row = rand() % MAX_ROWS;
        int col = rand() % MAX_COLS;
        while (card->cells[row][col].row!= -1) {
            row = rand() % MAX_ROWS;
            col = rand() % MAX_COLS;
        }
        card->cells[row][col].row = -1;
        card->num_cells_filled++;
    }
}

int is_card_complete(BingoCard *card) {
    return card->num_cells_filled == MAX_NUMBERS;
}

void print_card(BingoCard *card) {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            if (card->cells[i][j].row == -1) {
                printf(" ");
            } else {
                printf("%d ", card->cells[i][j].row + 1);
            }
        }
        printf("\n");
    }
}

int main() {
    int i;
    BingoCard cards[10];
    for (i = 0; i < 10; i++) {
        generate_card(&cards[i]);
    }
    for (i = 0; i < 10; i++) {
        print_card(&cards[i]);
        printf("\n");
    }
    return 0;
}