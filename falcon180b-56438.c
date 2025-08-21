//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 5
#define MAX_COLS 5
#define MAX_NUMBERS 24

int main() {
    int bingoCards[MAX_ROWS][MAX_COLS] = {{0}};
    int numbers[MAX_NUMBERS] = {0};
    int i, j, k, l;
    char input[10];
    int flag = 0;

    // Fill the bingo card with random numbers
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            bingoCards[i][j] = rand() % 75 + 1;
        }
    }

    // Print the bingo card
    printf("Bingo Card:\n");
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            printf("%d ", bingoCards[i][j]);
        }
        printf("\n");
    }

    // Generate random numbers
    for (k = 0; k < MAX_NUMBERS; k++) {
        numbers[k] = rand() % 75 + 1;
    }

    // Call the numbers
    for (l = 0; l < MAX_NUMBERS; l++) {
        printf("Number %d: %d\n", l + 1, numbers[l]);
        for (i = 0; i < MAX_ROWS; i++) {
            for (j = 0; j < MAX_COLS; j++) {
                if (bingoCards[i][j] == numbers[l]) {
                    bingoCards[i][j] = 0;
                }
            }
        }
        // Check for bingo
        for (i = 0; i < MAX_ROWS; i++) {
            flag = 1;
            for (j = 0; j < MAX_COLS; j++) {
                if (bingoCards[i][j]!= 0) {
                    flag = 0;
                    break;
                }
            }
            if (flag) {
                printf("Bingo! Player %d wins!\n", l + 1);
                break;
            }
        }
        if (flag) {
            break;
        }
    }

    return 0;
}