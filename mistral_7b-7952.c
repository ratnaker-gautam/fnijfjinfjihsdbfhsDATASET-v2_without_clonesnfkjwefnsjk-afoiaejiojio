//MISTRAL-7B DATASET v1.0 Category: Bingo Simulator ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 5
#define NUMBERS_TO_GENERATE 25

typedef struct {
    int card[ROWS][COLS];
    int marked[ROWS][COLS];
} BingoCard;

void print_card(BingoCard *card) {
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            if (card->marked[i][j]) {
                printf("%c ", '█');
            } else {
                printf("%d ", card->card[i][j]);
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    BingoCard user_card;

    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            user_card.card[i][j] = rand() % 75 + 1;
            user_card.marked[i][j] = 0;
        }
    }

    int numbers[NUMBERS_TO_GENERATE];
    for (int i = 0; i < NUMBERS_TO_GENERATE; ++i) {
        numbers[i] = rand() % 75 + 1;
    }

    int winning_numbers_count = 0;
    int winning_numbers[5];

    printf("Your bingo card:\n");
    print_card(&user_card);

    printf("\nGenerating %d winning numbers:\n", NUMBERS_TO_GENERATE);
    while (winning_numbers_count < 5) {
        int number = numbers[rand() % NUMBERS_TO_GENERATE];
        for (int i = 0; i < ROWS; ++i) {
            for (int j = 0; j < COLS; ++j) {
                if (user_card.card[i][j] == number && !user_card.marked[i][j]) {
                    user_card.marked[i][j] = 1;
                    winning_numbers[winning_numbers_count++] = number;
                    break;
                }
            }
            if (winning_numbers_count == 5) {
                break;
            }
        }
    }

    printf("\nCongratulations! You've won with these numbers:\n");
    for (int i = 0; i < 5; ++i) {
        printf("%d ", winning_numbers[i]);
    }
    printf("\n");

    printf("\nYour card after the win:\n");
    print_card(&user_card);

    return 0;
}