//LLAMA2-13B DATASET v1.0 Category: Game ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_LENGTH 1024
#define MAGIC_NUMBER 42

int main() {
    char magicWord[MAX_LENGTH];
    int guesses = 0;
    int correct = 0;

    // Generate a random magic word
    srand(time(NULL));
    for (int i = 0; i < MAX_LENGTH; i++) {
        magicWord[i] = 'a' + (rand() % 26);
    }

    // Print the magic word
    printf("The magic word is: %s\n", magicWord);

    // Loop until the user guesses the magic word
    while (1) {
        printf("Guess a letter: ");
        char guess = getchar();

        // Check if the user guessed the magic word
        for (int i = 0; i < MAX_LENGTH; i++) {
            if (magicWord[i] == guess) {
                correct++;
                break;
            }
        }

        // Keep track of the number of guesses
        guesses++;

        // Check if the user guessed the magic word correctly
        if (correct == MAX_LENGTH) {
            break;
        }

        // Print the number of guesses and the correct letters
        printf("Guesses: %d\nCorrect letters: %d\n", guesses, correct);
    }

    // Print the final result
    printf("Congratulations! You guessed the magic word in %d guesses.\n", guesses);

    return 0;
}