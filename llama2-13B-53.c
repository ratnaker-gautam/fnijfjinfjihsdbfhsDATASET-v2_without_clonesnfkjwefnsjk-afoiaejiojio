//LLAMA2-13B DATASET v1.0 Category: Educational ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define WORDS_TO_GUESS 5
#define GUESSES_LEFT 8
#define MIN_GUESS_LENGTH 3
#define MAX_GUESS_LENGTH 10

// Function to generate a random word
void generate_word(char *word) {
    int i, j;
    for (i = 0; i < WORDS_TO_GUESS; i++) {
        // Generate a random letter
        char letter = 'a' + (rand() % 26);
        // Add the letter to the word
        word[i] = letter;
        // Make sure the word is not too short or too long
        if (i == 0 || word[i - 1] != ' ') {
            word[i] = ' ';
        }
    }
    word[i] = '\0';
}

// Function to check if a guess is correct
int check_guess(char *word, char *guess) {
    int i, j;
    for (i = 0; i < strlen(word); i++) {
        if (word[i] != guess[i]) {
            return 0;
        }
    }
    return 1;
}

int main() {
    char word[100];
    char guess[100];
    int guesses_left = GUESSES_LEFT;

    // Generate a random word
    generate_word(word);

    // Print the word and the number of guesses left
    printf("Guess the word (%d guesses left):\n", guesses_left);
    printf("Word: %s\n", word);

    // Loop until all guesses are used up
    while (guesses_left > 0) {
        // Ask the user for a guess
        printf("Guess a letter (type 'q' to quit): ");
        fgets(guess, 100, stdin);

        // Check if the guess is correct
        if (check_guess(word, guess)) {
            // Print the correct guess and subtract one guess
            printf("Correct guess! You guessed %s\n", guess);
            guesses_left--;
        } else {
            // Print an incorrect guess and subtract one guess
            printf("Incorrect guess. You guessed %s\n", guess);
            guesses_left--;
        }
    }

    // Print the final result
    if (guesses_left == 0) {
        printf("You ran out of guesses! The word was %s\n", word);
    } else {
        printf("You guessed all the words! Congratulations!\n");
    }

    return 0;
}