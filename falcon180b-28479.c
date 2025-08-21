//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 5
#define MAX_NUMBERS 75

int bingo_cards[ROWS][COLS] = {
    {1, 2, 3, 4, 5},
    {6, 7, 8, 9, 10},
    {11, 12, 13, 14, 15},
    {16, 17, 18, 19, 20},
    {21, 22, 23, 24, 25}
};

int main() {
    int i, j, k, l, m, n, count, flag;
    int numbers[MAX_NUMBERS];
    char input[10];
    srand(time(NULL));

    for (i = 0; i < MAX_NUMBERS; i++) {
        numbers[i] = rand() % 75 + 1;
    }

    printf("Bingo Simulator\n");
    printf("-----------------\n");

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", bingo_cards[i][j]);
        }
        printf("\n");
    }

    printf("\n");

    for (i = 0; i < MAX_NUMBERS; i++) {
        printf("%d ", numbers[i]);
    }

    printf("\n");

    for (i = 0; i < MAX_NUMBERS; i++) {
        count = 0;
        for (j = 0; j < ROWS; j++) {
            for (k = 0; k < COLS; k++) {
                if (bingo_cards[j][k] == numbers[i]) {
                    count++;
                }
            }
        }

        if (count == 0) {
            printf("No %d found on any card.\n", numbers[i]);
        } else {
            printf("Found %d %d times.\n", numbers[i], count);
        }
    }

    return 0;
}