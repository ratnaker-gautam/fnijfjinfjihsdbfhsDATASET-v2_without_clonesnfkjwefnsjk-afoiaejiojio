//LLAMA2-13B DATASET v1.0 Category: Educational ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_STRING_LENGTH 1024
#define MAX_NUMBER_OF_GUESS 10

int main() {
    int correct_guesses = 0;
    int wrong_guesses = 0;
    char secret_word[MAX_STRING_LENGTH];
    int word_length = rand() % 10 + 1;
    int random_word[word_length];
    int i;

    // Generate a random secret word
    for (i = 0; i < word_length; i++) {
        random_word[i] = rand() % 26 + 'a';
    }

    // Print the secret word
    printf("Guess the secret word: ");
    for (i = 0; i < word_length; i++) {
        printf("%c", random_word[i]);
    }
    printf("\n");

    // Ask the user to guess the word
    do {
        char guess[MAX_STRING_LENGTH];
        printf("Enter your guess: ");
        fgets(guess, MAX_STRING_LENGTH, stdin);

        // Check if the guess is correct
        for (i = 0; i < word_length; i++) {
            if (guess[i] == random_word[i]) {
                correct_guesses++;
            } else {
                wrong_guesses++;
                break;
            }
        }

        // Display the result
        if (correct_guesses == word_length) {
            printf("Congratulations! You guessed the secret word correctly!\n");
        } else {
            printf("Too bad! You have %d incorrect guesses left\n", word_length - correct_guesses);
        }
    } while (correct_guesses < word_length);

    return 0;
}