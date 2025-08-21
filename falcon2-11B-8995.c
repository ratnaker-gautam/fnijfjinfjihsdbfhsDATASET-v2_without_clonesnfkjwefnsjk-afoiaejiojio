//Falcon2-11B DATASET v1.0 Category: Bingo Simulator ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#define NUM_BINGO_NUMBERS 75
#define BINGO_WINNER_MESSAGE "Bingo! You win!"
int main() {
    int bingo_numbers[NUM_BINGO_NUMBERS];
    int bingo_numbers_drawn[NUM_BINGO_NUMBERS];
    int bingo_numbers_remaining = NUM_BINGO_NUMBERS;
    int bingo_numbers_needed = 5;
    int current_bingo_number;
    int i;
    srand(time(NULL));
    for (i = 1; i <= NUM_BINGO_NUMBERS; i++) {
        bingo_numbers[i - 1] = i;
    }
    for (i = 0; i < bingo_numbers_remaining; i++) {
        current_bingo_number = rand() % bingo_numbers_remaining;
        bingo_numbers_drawn[i] = bingo_numbers[current_bingo_number - 1];
        printf("%d\n", bingo_numbers_drawn[i]);
        bingo_numbers_remaining--;
    }
    int bingo_row_count = 0;
    int bingo_column_count = 0;
    for (i = 0; i < bingo_numbers_remaining; i++) {
        int bingo_row_index = bingo_numbers_drawn[i] / 5;
        int bingo_column_index = bingo_numbers_drawn[i] % 5;
        if (bingo_row_count == 0 && bingo_column_count == 0) {
            if (bingo_numbers_drawn[i] == 1) {
                bingo_row_count++;
            }
            if (bingo_numbers_drawn[i] == 2) {
                bingo_column_count++;
            }
        } else if (bingo_row_count == 1 && bingo_column_count == 0) {
            if (bingo_numbers_drawn[i] == 3) {
                bingo_row_count++;
            }
        } else if (bingo_row_count == 1 && bingo_column_count == 1) {
            if (bingo_numbers_drawn[i] == 4) {
                bingo_column_count++;
            }
        } else if (bingo_row_count == 2 && bingo_column_count == 0) {
            if (bingo_numbers_drawn[i] == 5) {
                bingo_row_count++;
            }
        } else if (bingo_row_count == 2 && bingo_column_count == 1) {
            if (bingo_numbers_drawn[i] == 6) {
                bingo_column_count++;
            }
        } else if (bingo_row_count == 2 && bingo_column_count == 2) {
            if (bingo_numbers_drawn[i] == 7) {
                bingo_row_count++;
            }
        } else if (bingo_row_count == 3 && bingo_column_count == 0) {
            if (bingo_numbers_drawn[i] == 8) {
                bingo_row_count++;
            }
        } else if (bingo_row_count == 3 && bingo_column_count == 1) {
            if (bingo_numbers_drawn[i] == 9) {
                bingo_column_count++;
            }
        } else if (bingo_row_count == 3 && bingo_column_count == 2) {
            if (bingo_numbers_drawn[i] == 10) {
                bingo_column_count++;
            }
        } else if (bingo_row_count == 4 && bingo_column_count == 0) {
            if (bingo_numbers_drawn[i] == 11) {
                bingo_row_count++;
            }
        } else if (bingo_row_count == 4 && bingo_column_count == 1) {
            if (bingo_numbers_drawn[i] == 12) {
                bingo_column_count++;
            }
        } else if (bingo_row_count == 4 && bingo_column_count == 2) {
            if (bingo_numbers_drawn[i] == 13) {
                bingo_column_count++;
            }
        } else if (bingo_row_count == 4 && bingo_column_count == 3) {
            if (bingo_numbers_drawn[i] == 14) {
                bingo_column_count++;
            }
        } else if (bingo_row_count == 5 && bingo_column_count == 0) {
            if (bingo_numbers_drawn[i] == 15) {
                bingo_row_count++;
            }
        } else if (bingo_row_count == 5 && bingo_column_count == 1) {
            if (bingo_numbers_drawn[i] == 16) {
                bingo_column_count++;
            }
        } else if (bingo_row_count == 5 && bingo_column_count == 2) {
            if (bingo_numbers_drawn[i] == 17) {
                bingo_column_count++;
            }
        } else if (bingo_row_count == 5 && bingo_column_count == 3) {
            if (bingo_numbers_drawn[i] == 18) {
                bingo_column_count++;
            }
        } else if (bingo_row_count == 5 && bingo_column_count == 4) {
            if (bingo_numbers_drawn[i] == 19) {
                bingo_column_count++;
            }
        } else if (bingo_row_count == 5 && bingo_column_count == 5) {
            if (bingo_numbers_drawn[i] == 20) {
                bingo_column_count++;
            }
        }
    }
    if (bingo_row_count == 5 && bingo_column_count == 5) {
        printf("%s\n", BINGO_WINNER_MESSAGE);
    } else {
        printf("Sorry, you lost!\n");
    }
    return 0;
}