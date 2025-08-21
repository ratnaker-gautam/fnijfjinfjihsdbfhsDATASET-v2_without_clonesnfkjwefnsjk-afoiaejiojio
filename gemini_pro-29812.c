//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5

typedef struct {
    int numbers[BINGO_SIZE][BINGO_SIZE];
    int called_numbers[BINGO_SIZE * BINGO_SIZE];
    int called_count;
} BingoCard;

void print_card(BingoCard *card) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            printf("%2d ", card->numbers[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

void generate_card(BingoCard *card) {
    int numbers[BINGO_SIZE * BINGO_SIZE];
    for (int i = 0; i < BINGO_SIZE * BINGO_SIZE; i++) {
        numbers[i] = i + 1;
    }

    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            int index = rand() % (BINGO_SIZE * BINGO_SIZE - i * BINGO_SIZE - j);
            card->numbers[i][j] = numbers[index];
            numbers[index] = numbers[BINGO_SIZE * BINGO_SIZE - i * BINGO_SIZE - j - 1];
        }
    }
}

int check_row(BingoCard *card, int row) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (!card->called_numbers[card->numbers[row][i] - 1]) {
            return 0;
        }
    }
    return 1;
}

int check_column(BingoCard *card, int column) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (!card->called_numbers[card->numbers[i][column] - 1]) {
            return 0;
        }
    }
    return 1;
}

int check_diagonal(BingoCard *card) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (!card->called_numbers[card->numbers[i][i] - 1]) {
            return 0;
        }
    }
    return 1;
}

int check_reverse_diagonal(BingoCard *card) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (!card->called_numbers[card->numbers[i][BINGO_SIZE - i - 1] - 1]) {
            return 0;
        }
    }
    return 1;
}

int check_bingo(BingoCard *card) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (check_row(card, i) || check_column(card, i)) {
            return 1;
        }
    }
    if (check_diagonal(card) || check_reverse_diagonal(card)) {
        return 1;
    }
    return 0;
}

void call_number(BingoCard *card, int number) {
    card->called_numbers[number - 1] = 1;
    card->called_count++;
}

int main() {
    srand(time(NULL));

    BingoCard card;
    generate_card(&card);

    int called_numbers[BINGO_SIZE * BINGO_SIZE];
    for (int i = 0; i < BINGO_SIZE * BINGO_SIZE; i++) {
        called_numbers[i] = 0;
    }

    int number;
    while (!check_bingo(&card)) {
        number = rand() % (BINGO_SIZE * BINGO_SIZE) + 1;
        if (!called_numbers[number - 1]) {
            call_number(&card, number);
            called_numbers[number - 1] = 1;
            printf("Called number: %d\n", number);
            print_card(&card);
        }
    }

    printf("BINGO! Called count: %d\n", card.called_count);

    return 0;
}