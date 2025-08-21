//LLAMA2-13B DATASET v1.0 Category: Terminal Based Game ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GUESSES 10
#define MIN_GUESS 1
#define MAX_WORD_LENGTH 20

// Function to generate a random word
void generate_word() {
    int i, j, length;
    char word[MAX_WORD_LENGTH];

    length = rand() % (MAX_WORD_LENGTH - MIN_GUESS + 1) + MIN_GUESS;

    for (i = 0; i < length; i++) {
        word[i] = 'a' + (rand() % 26);
    }

    word[length] = '\0';
}

// Function to check if the guess is correct
int check_guess(char guess[], char word[]) {
    int i;

    for (i = 0; i < strlen(word); i++) {
        if (guess[i] != word[i]) {
            return 0;
        }
    }

    return 1;
}

int main() {
    int guesses_left = MAX_GUESSES;
    char guess[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];

    // Generate the random word
    generate_word();

    // Print the word
    printf("Here's the word: %s\n", word);

    do {
        // Ask the user for their guess
        printf("Guess a letter: ");
        fgets(guess, MAX_WORD_LENGTH, stdin);

        // Check if the guess is correct
        if (check_guess(guess, word)) {
            printf("Correct guess! You guessed %c\n", guess[0]);
            guesses_left--;
        } else {
            printf("Incorrect guess. You guessed %c, but the correct letter was %c\n", guess[0], word[0]);
        }
    } while (guesses_left > 0);

    // Print the final result
    if (guesses_left == 0) {
        printf("You won! The word was %s\n", word);
    } else {
        printf("You lost. The word was %s\n", word);
    }

    return 0;
}