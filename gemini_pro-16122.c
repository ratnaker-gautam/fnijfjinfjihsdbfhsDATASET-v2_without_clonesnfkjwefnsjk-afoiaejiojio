//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define NUM_COLUMNS 5
#define NUM_ROWS 5
#define WINNING_NUMBER_COUNT 5

typedef struct {
    int number;
    bool marked;
} BingoCell;

typedef struct {
    BingoCell cells[NUM_ROWS][NUM_COLUMNS];
} BingoCard;

void initialise_card(BingoCard *card) {
    int numbers[25];
    for (int i = 0; i < 25; i++) {
        numbers[i] = i + 1;
    }

    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLUMNS; j++) {
            int random_index = rand() % 25;
            card->cells[i][j].number = numbers[random_index];
            card->cells[i][j].marked = false;
            numbers[random_index] = numbers[24 - i];
        }
    }
}

void print_card(BingoCard *card) {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLUMNS; j++) {
            printf("%2d ", card->cells[i][j].number);
        }
        printf("\n");
    }
}

int check_for_win(BingoCard *card) {
    int winning_count = 0;

    // Check rows
    for (int i = 0; i < NUM_ROWS; i++) {
        int row_count = 0;
        for (int j = 0; j < NUM_COLUMNS; j++) {
            if (card->cells[i][j].marked) {
                row_count++;
            }
        }
        if (row_count == WINNING_NUMBER_COUNT) {
            winning_count++;
        }
    }

    // Check columns
    for (int j = 0; j < NUM_COLUMNS; j++) {
        int column_count = 0;
        for (int i = 0; i < NUM_ROWS; i++) {
            if (card->cells[i][j].marked) {
                column_count++;
            }
        }
        if (column_count == WINNING_NUMBER_COUNT) {
            winning_count++;
        }
    }

    // Check diagonals
    int diagonal_count_1 = 0;
    int diagonal_count_2 = 0;
    for (int i = 0, j = 0; i < NUM_ROWS && j < NUM_COLUMNS; i++, j++) {
        if (card->cells[i][j].marked) {
            diagonal_count_1++;
        }
        if (card->cells[i][NUM_COLUMNS - 1 - j].marked) {
            diagonal_count_2++;
        }
    }
    if (diagonal_count_1 == WINNING_NUMBER_COUNT || diagonal_count_2 == WINNING_NUMBER_COUNT) {
        winning_count++;
    }

    return winning_count;
}

int main(void) {
    srand(time(NULL));

    BingoCard card;
    initialise_card(&card);

    print_card(&card);

    printf("Enter bingo numbers: ");
    int number;
    while (scanf("%d", &number) != EOF) {
        for (int i = 0; i < NUM_ROWS; i++) {
            for (int j = 0; j < NUM_COLUMNS; j++) {
                if (card.cells[i][j].number == number) {
                    card.cells[i][j].marked = true;
                }
            }
        }
        int winning_count = check_for_win(&card);
        if (winning_count > 0) {
            printf("You won %d lines!\n", winning_count);
            break;
        }
    }

    return 0;
}