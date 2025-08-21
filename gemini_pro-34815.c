//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5

typedef struct {
    int number;
    int marked;
} BingoCell;

typedef struct {
    BingoCell cells[BINGO_SIZE][BINGO_SIZE];
} BingoCard;

void generate_random_card(BingoCard *card) {
    int numbers[25];
    for (int i = 0; i < 25; i++) {
        numbers[i] = i + 1;
    }

    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            int index = rand() % (25 - i * BINGO_SIZE - j);
            card->cells[i][j].number = numbers[index];
            numbers[index] = numbers[25 - i * BINGO_SIZE - j - 1];
        }
    }
}

void print_card(BingoCard *card) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            printf("%2d ", card->cells[i][j].number);
        }
        printf("\n");
    }
}

int check_bingo(BingoCard *card) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        int row_count = 0;
        int col_count = 0;
        for (int j = 0; j < BINGO_SIZE; j++) {
            row_count += card->cells[i][j].marked;
            col_count += card->cells[j][i].marked;
        }
        if (row_count == BINGO_SIZE || col_count == BINGO_SIZE) {
            return 1;
        }
    }

    int diagonal_count1 = 0;
    int diagonal_count2 = 0;
    for (int i = 0; i < BINGO_SIZE; i++) {
        diagonal_count1 += card->cells[i][i].marked;
        diagonal_count2 += card->cells[i][BINGO_SIZE - i - 1].marked;
    }

    if (diagonal_count1 == BINGO_SIZE || diagonal_count2 == BINGO_SIZE) {
        return 1;
    }

    return 0;
}

int main() {
    srand(time(NULL));

    BingoCard card;
    generate_random_card(&card);
    print_card(&card);

    int number;
    while (1) {
        printf("Enter a number (1-25): ");
        scanf("%d", &number);

        if (number < 1 || number > 25) {
            printf("Invalid number. Please enter a number between 1 and 25.\n");
            continue;
        }

        for (int i = 0; i < BINGO_SIZE; i++) {
            for (int j = 0; j < BINGO_SIZE; j++) {
                if (card.cells[i][j].number == number) {
                    card.cells[i][j].marked = 1;
                    break;
                }
            }
        }

        print_card(&card);

        if (check_bingo(&card)) {
            printf("Bingo!\n");
            break;
        }
    }

    return 0;
}