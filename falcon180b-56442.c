//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 5

void print_bingo_card(char card[ROWS][COLS]) {
    int i, j;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%c ", card[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    char bingo_card[ROWS][COLS];

    // Initialize the bingo card with random numbers
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            bingo_card[i][j] = rand() % 16 + 1;
        }
    }

    // Print the initial bingo card
    printf("Initial Bingo Card:\n");
    print_bingo_card(bingo_card);

    // Simulate marking numbers called out
    int called_numbers[15];
    int num_called_numbers = 0;

    while (num_called_numbers < 15) {
        int number = rand() % 16 + 1;

        if (number!= 0) {
            int found = 0;

            for (int i = 0; i < num_called_numbers; i++) {
                if (called_numbers[i] == number) {
                    found = 1;
                    break;
                }
            }

            if (!found) {
                called_numbers[num_called_numbers++] = number;
            }
        }
    }

    // Print the winning bingo card
    printf("\nWinning Bingo Card:\n");
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int number = bingo_card[i][j];

            if (number == called_numbers[j]) {
                printf("%c ", '*');
            } else {
                printf("%c ", number);
            }
        }
        printf("\n");
    }

    return 0;
}