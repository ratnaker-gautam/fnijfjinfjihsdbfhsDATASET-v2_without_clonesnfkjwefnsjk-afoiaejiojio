//LLAMA2-13B DATASET v1.0 Category: Game ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define SAFE_MIN(x, y) ((x) < (y) ? (x) : (y))
#define SAFE_MAX(x, y) ((x) > (y) ? (x) : (y))

int main() {
    int safe_guess = 0;
    char secret_word[] = "The quick brown fox jumps over the lazy dog";
    char guess[100];

    // Generate a random secret word
    srand(time(NULL));
    for (int i = 0; i < sizeof(secret_word) - 1; i++) {
        secret_word[i] = 'a' + (rand() % 26);
    }

    // Prompt the user to guess the secret word
    printf("Guess the secret word: ");
    fgets(guess, 100, stdin);

    // Check if the user's guess is valid
    if (strlen(guess) > 0 && guess[0] != '#') {
        // Calculate the Levenshtein distance between the user's guess and the secret word
        int distance = levenshtein(guess, secret_word);

        // Check if the user's guess is correct
        if (distance == 0) {
            printf("Congratulations! You guessed the secret word correctly!\n");
        } else {
            // Calculate the minimum number of characters the user needs to change to guess the secret word correctly
            int min_changes = SAFE_MIN(distance, strlen(guess));

            // Print the minimum number of changes and the correct guess
            printf("You were off by %d characters. Here's the correct guess: %s\n", min_changes, secret_word);
        }
    } else {
        printf("Please enter a valid guess. Try again!\n");
    }

    return 0;
}

// Helper function to calculate the Levenshtein distance between two strings
int levenshtein(char *guess, char *secret_word) {
    int m = strlen(guess);
    int n = strlen(secret_word);
    int d[m + 1][n + 1];
    int i, j;

    // Initialize the distance matrix
    for (i = 0; i <= m; i++) {
        d[i][0] = i;
    }
    for (j = 0; j <= n; j++) {
        d[0][j] = j;
    }

    // Fill in the distance matrix
    for (i = 1; i <= m; i++) {
        for (j = 1; j <= n; j++) {
            if (guess[i - 1] == secret_word[j - 1]) {
                d[i][j] = d[i - 1][j - 1];
            } else {
                d[i][j] = SAFE_MIN(d[i - 1][j], d[i][j - 1]) + 1;
            }
        }
    }

    // Return the Levenshtein distance
    return d[m][n];
}