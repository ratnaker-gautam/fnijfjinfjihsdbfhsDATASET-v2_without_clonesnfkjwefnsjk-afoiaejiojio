//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 5
#define MAX_COLS 5
#define MAX_NUMBERS 75

int main() {
    srand(time(NULL));
    int bingo_board[MAX_ROWS][MAX_COLS] = {{0}};
    int called_numbers[MAX_NUMBERS] = {0};
    int num_called_numbers = 0;
    int num_rows = 0;
    int num_cols = 0;
    int row, col, val;
    int i;
    int player_won = 0;

    printf("Welcome to C Bingo Simulator!\n\n");

    // Initialize the bingo board with random numbers
    for (row = 0; row < MAX_ROWS; row++) {
        for (col = 0; col < MAX_COLS; col++) {
            val = rand() % 15 + 1;
            bingo_board[row][col] = val;
            printf("%d ", val);
        }
        printf("\n");
    }

    // Call out random numbers
    while (num_called_numbers < MAX_NUMBERS) {
        val = rand() % 15 + 1;
        for (i = 0; i < MAX_NUMBERS; i++) {
            if (called_numbers[i] == val) {
                break;
            }
        }
        if (i == MAX_NUMBERS) {
            called_numbers[num_called_numbers++] = val;
            printf("%d ", val);
        }
    }

    // Check for a winner
    for (row = 0; row < MAX_ROWS; row++) {
        for (col = 0; col < MAX_COLS; col++) {
            if (bingo_board[row][col] == called_numbers[num_called_numbers - 1]) {
                num_rows++;
            }
            if (col == (MAX_COLS - 1)) {
                num_cols++;
            }
        }
    }
    if (num_rows == MAX_ROWS || num_cols == MAX_COLS) {
        player_won = 1;
    }

    // Print the final bingo board
    printf("\n\nFinal Bingo Board:\n");
    for (row = 0; row < MAX_ROWS; row++) {
        for (col = 0; col < MAX_COLS; col++) {
            printf("%d ", bingo_board[row][col]);
        }
        printf("\n");
    }

    if (player_won) {
        printf("\nCongratulations, you won!\n");
    } else {
        printf("\nSorry, you didn't win this time.\n");
    }

    return 0;
}