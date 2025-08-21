//LLAMA2-13B DATASET v1.0 Category: Terminal Based Game ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SENTENCE_LENGTH 50
#define MAX_GUESS_LENGTH 20

// Function to generate a random word
void generate_word(char *word) {
    int i, j;
    for (i = 0; i < MAX_SENTENCE_LENGTH; i++) {
        word[i] = 'a' + (rand() % 26);
    }
}

// Function to check if the player's guess is correct
int check_guess(char *word, char *guess) {
    int i, j;
    for (i = 0; i < MAX_GUESS_LENGTH; i++) {
        if (word[i] != guess[i]) {
            return 0;
        }
    }
    return 1;
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    char guess[MAX_GUESS_LENGTH];
    int correct = 0;

    // Initialize the sentence and guess
    for (int i = 0; i < MAX_SENTENCE_LENGTH; i++) {
        sentence[i] = 'a' + (rand() % 26);
    }
    for (int i = 0; i < MAX_GUESS_LENGTH; i++) {
        guess[i] = 'a' + (rand() % 26);
    }

    // Game loop
    while (1) {
        // Display the sentence so far
        for (int i = 0; i < MAX_SENTENCE_LENGTH; i++) {
            printf("%c", sentence[i]);
        }
        printf("\n");

        // Ask the player for their guess
        printf("Guess a word: ");
        fgets(guess, MAX_GUESS_LENGTH, stdin);

        // Check if the player's guess is correct
        if (check_guess(sentence, guess)) {
            correct++;
            printf("Correct! The word was %s.\n", sentence);
        } else {
            printf("Incorrect. The word was %s.\n", sentence);
        }

        // Generate a new word for the sentence
        generate_word(sentence);
    }

    return 0;
}