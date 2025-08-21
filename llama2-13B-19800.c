//LLAMA2-13B DATASET v1.0 Category: Game ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 1024
#define MIN_LENGTH 10

int main() {
    srand(time(NULL));

    // Create a random word
    char word[MAX_LENGTH];
    for (int i = 0; i < MAX_LENGTH; i++) {
        word[i] = 'a' + (rand() % 26);
    }

    // Print the word in a creative way
    for (int i = 0; i < MAX_LENGTH; i++) {
        printf("%c%s", word[i], (i == MAX_LENGTH - 1) ? "\n" : " ");
    }

    // Ask the user for input
    printf("Enter a length between %d and %d (inclusive): ", MIN_LENGTH, MAX_LENGTH);
    int length = rand() % (MIN_LENGTH - 1) + 1;

    // Create a new word with the given length
    char new_word[length];
    for (int i = 0; i < length; i++) {
        new_word[i] = 'a' + (rand() % 26);
    }

    // Print the new word in a creative way
    for (int i = 0; i < length; i++) {
        printf("%c%s", new_word[i], (i == length - 1) ? "\n" : " ");
    }

    // Ask the user to guess the word
    printf("Guess the word: ");

    // Get the user's input
    char guess[MAX_LENGTH];
    fgets(guess, MAX_LENGTH, stdin);

    // Check if the user guessed the word correctly
    int correct = strcmp(word, guess);
    if (correct == 0) {
        printf("Congratulations! You guessed the word correctly!\n");
    } else {
        printf("Sorry, you didn't guess the word correctly. The correct answer was %s\n", word);
    }

    return 0;
}