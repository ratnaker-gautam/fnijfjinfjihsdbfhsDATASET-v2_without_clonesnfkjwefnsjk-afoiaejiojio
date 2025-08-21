//Falcon2-11B DATASET v1.0 Category: Bingo Simulator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    // Generate a random bingo board with 5 rows and 5 columns
    int board[5][5];
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            board[i][j] = rand() % 25 + 1;
        }
    }

    // Print the bingo board
    printf("Bingo Board:\n");
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    // Generate a list of numbers to call out
    srand(time(NULL));
    int numbers[25];
    for (int i = 0; i < 25; i++) {
        numbers[i] = rand() % 25 + 1;
    }

    // Call out the numbers until someone wins
    int called[5];
    int called_count = 0;
    int winner_row = 0;
    int winner_col = 0;
    int winner_num = 0;
    while (called_count < 5) {
        int random_index = rand() % 25;
        if (random_index < 25) {
            called[called_count++] = random_index;
        }
        for (int i = 0; i < 5; i++) {
            for (int j = 0; j < 5; j++) {
                if (called[called_count - 1] == board[i][j]) {
                    winner_row = i;
                    winner_col = j;
                    winner_num = board[i][j];
                    break;
                }
            }
            if (winner_row!= 0 && winner_col!= 0) {
                break;
            }
        }
        if (winner_row!= 0 && winner_col!= 0) {
            printf("Bingo! Row: %d, Col: %d, Number: %d\n", winner_row, winner_col, winner_num);
            break;
        }
    }

    return 0;
}