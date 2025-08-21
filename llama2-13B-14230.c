//LLAMA2-13B DATASET v1.0 Category: Educational ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 100
#define MIN_LENGTH 5

// Function to generate a random word
void generate_word(char *word) {
    int i, j, length;
    char letters[26];

    // Generate a random length for the word (5-100)
    length = rand() % (MAX_LENGTH - MIN_LENGTH) + MIN_LENGTH;

    // Generate a random sequence of letters
    for (i = 0; i < length; i++) {
        letters[i] = 'a' + (rand() % 26);
    }

    // Copy the random sequence of letters into the word
    strcpy(word, letters);
}

int main() {
    char word[MAX_LENGTH];
    int correct_guesses = 0;

    // Generate a random word
    generate_word(word);

    // Print the word and ask the user to guess
    printf("Guess the word: %s\n", word);

    // Loop until the user correctly guesses the word
    while (1) {
        // Get a guess from the user
        printf("Enter a guess: ");
        fgets(word, MAX_LENGTH, stdin);

        // Check if the guess is correct
        if (strcmp(word, word) == 0) {
            correct_guesses++;
            break;
        }

        // If the guess is not correct, print a hint
        else {
            printf("Too bad! The letter %c does not appear in the word.\n", word[0]);
        }
    }

    // Print the final result
    printf("You guessed the word %d times.\n", correct_guesses);

    return 0;
}