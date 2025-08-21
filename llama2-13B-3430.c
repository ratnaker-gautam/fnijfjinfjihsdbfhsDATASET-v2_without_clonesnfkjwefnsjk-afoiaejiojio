//LLAMA2-13B DATASET v1.0 Category: Game ; Style: optimized
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

#define MAX_LENGTH 1024
#define MAX_NUMBER 1000

int main() {
    int num_guesses = 0;
    int correct = 0;
    int incorrect = 0;
    int guess;
    char secret_word[MAX_LENGTH];
    char guessed_word[MAX_LENGTH];

    // Generate a secret word
    srand(time(NULL));
    for (int i = 0; i < MAX_LENGTH; i++) {
        secret_word[i] = 'a' + (rand() % 26);
    }

    // Prompt the user to guess the word
    printf("Welcome to the guessing game! I'm thinking of a word...\n");
    printf("You have %d guesses left.\n", MAX_NUMBER);

    // Loop until the user correctly guesses the word
    while (num_guesses < MAX_NUMBER) {
        // Prompt the user to enter a guess
        printf("Enter a guess: ");
        fgets(guessed_word, MAX_LENGTH, stdin);

        // Check if the guess is correct
        for (int i = 0; i < strlen(guessed_word); i++) {
            if (guessed_word[i] != secret_word[i]) {
                incorrect++;
                break;
            }
        }

        // Update the number of correct and incorrect guesses
        if (incorrect == 0) {
            correct++;
        }
        num_guesses++;

        // Print feedback to the user
        if (incorrect == 0) {
            printf("Great job! You guessed it correctly!\n");
        } else {
            printf("Oops, that's not correct. You have %d guesses left.\n", MAX_NUMBER - num_guesses);
        }
    }

    // Print the final results
    printf("You guessed %d words correctly out of %d attempts.\n", correct, num_guesses);

    return 0;
}