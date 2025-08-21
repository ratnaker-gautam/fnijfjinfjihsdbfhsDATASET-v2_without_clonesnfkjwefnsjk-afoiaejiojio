//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 1024
#define MAGIC_NUMBER 42

int main() {
    char secret_message[MAX_LENGTH];
    int num_guesses = 0;

    // Generate a random secret message
    srand(time(NULL));
    for (int i = 0; i < MAX_LENGTH; i++) {
        secret_message[i] = 'a' + (rand() % 26);
    }

    // Prompt the user to guess the message
    printf("Guess the secret message:\n");

    while (1) {
        // Get the user's guess
        char guess[MAX_LENGTH];
        fgets(guess, MAX_LENGTH, stdin);

        // Check if the guess is correct
        int guess_len = strlen(guess);
        if (guess_len == MAX_LENGTH) {
            printf("You guessed the message correctly! It was: %s\n", secret_message);
            break;
        }

        // Increment the number of guesses
        num_guesses++;

        // Print a hint
        printf("You have %d guesses left.\n", num_guesses);
        printf("Here's a hint: %c appears in the message %d times.\n", secret_message[0], secret_message[0] - 'a');
    }

    // Print the final result
    if (num_guesses == MAX_LENGTH) {
        printf("You ran out of guesses! The secret message was: %s\n", secret_message);
    } else {
        printf("You guessed the message correctly, but you used up all your guesses. Better luck next time!\n");
    }

    return 0;
}