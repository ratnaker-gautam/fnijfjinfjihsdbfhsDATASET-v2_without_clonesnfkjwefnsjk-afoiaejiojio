//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 5
#define MAX_NUMBERS 24

void print_bingo_card(int card[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; ++i) {
        for (j = 0; j < COLS; ++j) {
            printf("%d ", card[i][j]);
        }
        printf("\n");
    }
}

void generate_bingo_card(int card[ROWS][COLS]) {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < ROWS; ++i) {
        for (j = 0; j < COLS; ++j) {
            card[i][j] = rand() % MAX_NUMBERS + 1;
        }
    }
}

int main() {
    int bingo_card[ROWS][COLS];
    int i, j, k;

    // Generate a random bingo card
    generate_bingo_card(bingo_card);

    // Print the initial bingo card
    printf("Initial Bingo Card:\n");
    print_bingo_card(bingo_card);

    // Simulate the bingo game
    while (1) {
        int called_number;

        // Call a random number
        srand(time(NULL));
        called_number = rand() % MAX_NUMBERS + 1;

        // Check if the called number is on the bingo card
        int found = 0;
        for (i = 0; i < ROWS; ++i) {
            for (j = 0; j < COLS; ++j) {
                if (bingo_card[i][j] == called_number) {
                    found = 1;
                    break;
                }
            }
            if (found) break;
        }

        // Print the updated bingo card
        printf("\nCalled number: %d\n", called_number);
        if (found) {
            printf("You got a bingo! Congratulations!\n");
            break;
        } else {
            printf("Sorry, %d is not on your bingo card.\n", called_number);
        }
    }

    return 0;
}