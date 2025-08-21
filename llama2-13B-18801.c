//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_LENGTH 1024
#define MAGIC_NUMBER 42

int main() {
    int i, j, k;
    char magic_word[MAX_LENGTH];
    char guess[MAX_LENGTH];
    int attempts = 0;

    srand(time(NULL));

    printf("Welcome to the Magic Word Game! \n");

    // Generate a random magic word
    for (i = 0; i < MAX_LENGTH; i++) {
        magic_word[i] = rand() % 26 + 'a';
    }

    printf("The magic word is: %s\n", magic_word);

    // Guess the magic word
    for (i = 0; i < MAX_LENGTH; i++) {
        printf("Guess a letter: ");
        scanf("%c", guess + i);

        // Check if the letter is in the magic word
        for (j = 0; j < i; j++) {
            if (guess[j] == magic_word[j]) {
                // If the letter is in the magic word, increment the position
                guess[j] = magic_word[j] - 'a' + 'A';
                break;
            }
        }

        // Check if the letter is not in the magic word
        if (j == i) {
            // If the letter is not in the magic word, print an error message
            printf("Error: Letter %c is not in the magic word\n", guess[j]);
            attempts++;
        }
    }

    // Check if the user guessed the magic word correctly
    if (strcmp(guess, magic_word) == 0) {
        printf("Congratulations! You guessed the magic word correctly! \n");
    } else {
        printf("Better luck next time! You have %d attempts left\n", attempts);
    }

    return 0;
}