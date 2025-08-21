//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 5
#define MAX_NUMBERS 75

int main() {
    int bingo_card[ROWS][COLS];
    int numbers[MAX_NUMBERS];
    int i, j, k, num, count;
    char input[10];

    srand(time(NULL));

    // Fill the bingo card with random numbers
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            bingo_card[i][j] = rand() % 100;
        }
    }

    // Print the bingo card
    printf("Bingo Card:\n");
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", bingo_card[i][j]);
        }
        printf("\n");
    }

    // Generate random numbers
    for (k = 0; k < MAX_NUMBERS; k++) {
        num = rand() % 100;
        if (num!= 0) {
            printf("Number %d: %d\n", k + 1, num);
        }
    }

    // Check for a win
    count = 0;
    while (count < 5) {
        printf("Enter a number (0 to %d): ", MAX_NUMBERS - 1);
        scanf("%s", input);
        num = atoi(input);
        if (num >= 1 && num <= MAX_NUMBERS) {
            for (i = 0; i < ROWS; i++) {
                for (j = 0; j < COLS; j++) {
                    if (bingo_card[i][j] == num) {
                        bingo_card[i][j] = 0;
                        count++;
                        break;
                    }
                }
                if (count >= 5) {
                    break;
                }
            }
        } else {
            printf("Invalid input.\n");
        }
    }

    // Print the final bingo card
    printf("\nFinal Bingo Card:\n");
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", bingo_card[i][j]);
        }
        printf("\n");
    }

    return 0;
}