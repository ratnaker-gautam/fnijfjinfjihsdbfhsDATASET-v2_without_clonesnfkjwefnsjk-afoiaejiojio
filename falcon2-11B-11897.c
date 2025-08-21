//Falcon2-11B DATASET v1.0 Category: Memory Game ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int n = 4; // Number of pairs
    int pairs[n][2]; // Array to hold pairs
    int i;
    int j;

    srand(time(NULL)); // Seed random number generator

    for (i = 0; i < n; i++) {
        pairs[i][0] = rand() % n; // Randomly select a position for the pair
        pairs[i][1] = rand() % n; // Randomly select a position for the pair
    }

    int correct = 0; // Counter for correct matches
    int count = 0; // Counter for total number of pairs

    while (count < n) {
        int first, second;

        printf("Turn: %d\n", count + 1);
        for (i = 0; i < n; i++) {
            if (count == pairs[i][0]) {
                first = pairs[i][0];
                second = pairs[i][1];
            }
            if (count == pairs[i][1]) {
                first = pairs[i][1];
                second = pairs[i][0];
            }
            printf("%d ", pairs[i][0]);
            if (first == second) {
                printf("(correct) ");
                correct++;
            } else {
                printf("(incorrect) ");
            }
        }
        printf("\n");
        count++;
    }

    printf("Game Over\n");
    printf("Correct matches: %d\n", correct);

    return 0;
}