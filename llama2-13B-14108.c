//LLAMA2-13B DATASET v1.0 Category: Game ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 1024
#define MIN_GUESS 1
#define MAX_GUESS 100

int main() {
    int guess = MIN_GUESS;
    int correct = 0;
    char secret_word[MAX_LENGTH];

    printf("Welcome to the Word Guessing Game!\n");

    // Generate a secret word
    srand(time(NULL));
    for (int i = 0; i < MAX_LENGTH; i++) {
        secret_word[i] = 'a' + (rand() % 26);
    }

    printf("My secret word has %d letters.\n", strlen(secret_word));

    // Game loop
    while (guess != correct) {
        printf("Guess a letter! (%d remaining guesses)\n", MAX_GUESS - guess);

        // Get the user's guess
        scanf("%c", &guess);

        // Check if the guess is correct
        for (int i = 0; i < strlen(secret_word); i++) {
            if (guess == secret_word[i]) {
                correct++;
            }
        }

        // Update the guess and print the result
        printf("You guessed %c, but it's not in my word.\n", guess);

        // Check if the user ran out of guesses
        if (guess == MAX_GUESS) {
            printf("You ran out of guesses! The secret word was: %s\n", secret_word);
            break;
        }
    }

    // Print the final result
    if (correct == strlen(secret_word)) {
        printf("Congratulations! You guessed the secret word in %d attempts.\n", guess);
    } else {
        printf("Too bad! You didn't guess the secret word in %d attempts.\n", guess);
    }

    return 0;
}