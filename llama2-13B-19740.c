//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LENGTH 20
#define MAX_GUESSES 5

// Global variables
const char *romantic_messages[] = {
    "You are the sun to my sky.",
    "You are the stars that light my way.",
    "You are the fire that burns within my heart.",
    "You are the melody that fills my soul.",
    "You are the love that sets my heart aglow."
};

int main() {
    // Game variables
    int guesses_left = MAX_GUESSES;
    int correct_guesses = 0;
    char name[MAX_NAME_LENGTH];

    // Print romantic message and prompt player to guess name
    printf("Welcome to my heart's desire!\n");
    printf("I have a secret crush, can you guess their name?\n");
    printf("You have %d guesses left.\n", guesses_left);

    // Loop until player guesses correctly or runs out of guesses
    while (guesses_left > 0) {
        // Ask player for guess
        printf("Enter the name of my secret crush: ");
        fgets(name, MAX_NAME_LENGTH, stdin);

        // Check if guess is correct
        if (strcmp(name, "John") == 0) {
            correct_guesses++;
            printf("Correct! My secret crush is John.\n");
        } else if (strcmp(name, "Jane") == 0) {
            correct_guesses++;
            printf("Correct! My secret crush is Jane.\n");
        } else {
            printf("Incorrect. You have %d guesses left.\n", guesses_left);
        }

        // Update guesses left
        guesses_left--;
    }

    // Print final message based on correct guesses
    if (correct_guesses == 2) {
        printf("Congratulations! You guessed both John and Jane correctly. You are a true romantic at heart!\n");
    } else if (correct_guesses == 1) {
        printf("Well done! You guessed either John or Jane correctly. You have a good heart, but maybe not the best memory.\n");
    } else {
        printf("Oh my heart! It seems you didn't guess anyone correctly. But that's okay, I still love you anyways! Let's try again sometime?");
    }

    return 0;
}