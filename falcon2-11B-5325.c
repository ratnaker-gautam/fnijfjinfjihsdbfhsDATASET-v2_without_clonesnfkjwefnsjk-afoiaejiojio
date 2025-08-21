//Falcon2-11B DATASET v1.0 Category: Bingo Simulator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    // Set up a random number generator
    srand(time(NULL));

    // Print a welcome message
    printf("Welcome to the Peaceful C Bingo Simulator!\n");

    // Generate a random bingo card
    int card[5][5] = {0};
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            int number = rand() % 25 + 1;
            if (card[i][j] == 0) {
                card[i][j] = number;
            }
        }
    }

    // Print the bingo card
    printf("Bingo Card:\n");
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            printf("%d ", card[i][j]);
        }
        printf("\n");
    }

    // Play the bingo game
    int calls[25] = {0};
    int called = 0;
    int bingo = 0;

    while (bingo == 0) {
        // Generate a random call
        int call = rand() % 25 + 1;

        // Check if the call matches any numbers on the card
        for (int i = 0; i < 5; i++) {
            for (int j = 0; j < 5; j++) {
                if (call == card[i][j]) {
                    calls[call - 1]++;
                    called++;
                    if (called == 5) {
                        bingo = 1;
                    }
                }
            }
        }
    }

    // Print the results
    if (bingo == 1) {
        printf("Bingo!\n");
    } else {
        printf("No bingo this time.\n");
    }

    return 0;
}