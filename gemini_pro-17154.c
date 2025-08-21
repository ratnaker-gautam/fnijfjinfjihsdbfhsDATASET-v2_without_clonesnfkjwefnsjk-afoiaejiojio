//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 4

int main() {
    int grid[N][N];
    int i, j, k, l, m, n;
    int score = 0;
    int first_card_i, first_card_j;

    // Initialize the grid
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            grid[i][j] = -1;
        }
    }

    // Place the pairs of numbers randomly in the grid
    srand(time(NULL));
    for (k = 0; k < N * N / 2; k++) {
        i = rand() % N;
        j = rand() % N;
        while (grid[i][j] != -1) {
            i = rand() % N;
            j = rand() % N;
        }
        grid[i][j] = k;

        l = rand() % N;
        m = rand() % N;
        while (grid[l][m] != -1 || (i == l && j == m)) {
            l = rand() % N;
            m = rand() % N;
        }
        grid[l][m] = k;
    }

    // Print the grid
    printf("The grid:\n");
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    // Get the player's guesses
    while (score < N * N / 2) {
        printf("Guess a pair of cards (enter the row and column numbers, separated by a space): ");
        scanf("%d %d", &i, &j);

        // Check if the cards match
        if (grid[i][j] == grid[first_card_i][first_card_j]) {
            printf("You got a match!\n");
            score++;

            // Remove the cards from the grid
            grid[i][j] = -1;
            grid[first_card_i][first_card_j] = -1;
        } else {
            printf("Sorry, that's not a match.\n");
        }

        // Update the first card guess
        first_card_i = i;
        first_card_j = j;
    }

    // Print the final score
    printf("Your final score is %d.\n", score);

    return 0;
}