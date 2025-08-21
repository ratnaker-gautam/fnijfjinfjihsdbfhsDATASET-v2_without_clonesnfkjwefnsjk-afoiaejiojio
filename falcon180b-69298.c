//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 5
#define MAX_NUMBERS 75

int main() {
    int bingo_cards[ROWS][COLS];
    int numbers[MAX_NUMBERS];
    int i, j, k, num, count;
    char choice;
    srand(time(NULL));

    // Initialize the bingo cards
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            bingo_cards[i][j] = 0;
        }
    }

    // Generate random numbers
    for (i = 0; i < MAX_NUMBERS; i++) {
        num = rand() % 75 + 1;
        while (num == 0 || num == 1) {
            num = rand() % 75 + 1;
        }
        numbers[i] = num;
    }

    // Print the bingo cards
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (bingo_cards[i][j] == 0) {
                printf(" %d ", numbers[k]);
                k++;
            } else {
                printf(" X ");
            }
        }
        printf("\n");
    }

    // Play the game
    while (1) {
        printf("Press 'n' to generate a new number or 'q' to quit: ");
        scanf(" %c", &choice);
        if (choice == 'n') {
            printf("New number: %d\n", numbers[k]);
            k++;
        } else if (choice == 'q') {
            break;
        }
    }

    // Check for winners
    for (i = 0; i < ROWS; i++) {
        count = 0;
        for (j = 0; j < COLS; j++) {
            if (bingo_cards[i][j] == numbers[k]) {
                count++;
            }
        }
        if (count == COLS) {
            printf("Player %d wins!\n", i + 1);
            break;
        }
    }

    return 0;
}