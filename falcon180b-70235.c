//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 5
#define NUMBERS 75

int main() {
    srand(time(NULL));
    int bingo_cards[ROWS][COLS];
    char card_letters[ROWS] = {'B', 'I', 'N', 'G', 'O'};
    int i, j, k;

    // Initialize bingo cards with random numbers from 1 to 75
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            do {
                bingo_cards[i][j] = rand() % NUMBERS + 1;
            } while (bingo_cards[i][j] == 0);
        }
    }

    // Print the initial state of the bingo cards
    printf("Initial State of Bingo Cards:\n");
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", bingo_cards[i][j]);
        }
        printf("\n");
    }

    // Simulate the game by calling random numbers
    int called_numbers[NUMBERS];
    int num_called = 0;
    while (num_called < NUMBERS) {
        int num = rand() % NUMBERS + 1;
        if (num!= 0) {
            called_numbers[num_called++] = num;
        }
    }

    // Check if any player has won the game
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            int row_won = 1, col_won = 1;
            for (k = 0; k < COLS; k++) {
                if (bingo_cards[i][k]!= called_numbers[k]) {
                    row_won = 0;
                    break;
                }
            }
            for (k = 0; k < ROWS; k++) {
                if (bingo_cards[k][j]!= called_numbers[k]) {
                    col_won = 0;
                    break;
                }
            }
            if (row_won && col_won) {
                printf("Player %c has won the game!\n", card_letters[i]);
                break;
            }
        }
    }

    return 0;
}