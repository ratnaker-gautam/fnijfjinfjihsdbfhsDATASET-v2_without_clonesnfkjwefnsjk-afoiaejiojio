//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 5
#define MAX_NUMBERS 75

int main() {
    int bingo_card[ROWS][COLS];
    int numbers[MAX_NUMBERS];
    int num_drawn = 0;
    int num_bingo = 0;
    int player_won = 0;
    int i, j, k;

    // Initialize the numbers array
    for (i = 0; i < MAX_NUMBERS; i++) {
        numbers[i] = i + 1;
    }

    // Shuffle the numbers array
    srand(time(NULL));
    for (i = 0; i < MAX_NUMBERS; i++) {
        j = rand() % MAX_NUMBERS;
        int temp = numbers[i];
        numbers[i] = numbers[j];
        numbers[j] = temp;
    }

    // Print the bingo card
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            bingo_card[i][j] = numbers[num_drawn++];
        }
    }

    // Print the numbers as they are drawn
    for (i = 0; i < MAX_NUMBERS; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n");

    // Check for a winner
    while (num_bingo < MAX_NUMBERS) {
        for (i = 0; i < ROWS; i++) {
            for (j = 0; j < COLS; j++) {
                if (bingo_card[i][j] == numbers[num_drawn]) {
                    num_bingo++;
                }
            }
        }
        num_drawn++;
    }

    // Print the final bingo card
    printf("\n");
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", bingo_card[i][j]);
        }
        printf("\n");
    }

    // Print the winner
    if (num_bingo == MAX_NUMBERS) {
        printf("We have a winner!\n");
    } else {
        printf("No winner this time.\n");
    }

    return 0;
}