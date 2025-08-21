//LLAMA2-13B DATASET v1.0 Category: Game ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 100
#define MAGIC_NUMBER 42

int main() {
    // Initialize the game state
    char word[MAX_LENGTH];
    int score = 0;
    int guesses = 0;

    // Set the random word
    srand(time(NULL));
    word[0] = 'A' + (rand() % 26);
    word[1] = 'A' + (rand() % 26);
    word[2] = 'A' + (rand() % 26);
    word[3] = '\0';

    // Welcome the player
    printf("Welcome to the Immersive C Game!\n");

    // Start the game loop
    while (1) {
        // Display the word so far
        printf("Guess a letter: ");
        for (int i = 0; i < 4; i++) {
            printf("%c", word[i]);
        }
        printf("\n");

        // Get the player's guess
        char guess = getchar();

        // Check if the guess is correct
        int index = strchr(word, guess) - word;
        if (index != -1) {
            // Update the word and score
            word[index] = guess;
            score++;
            guesses++;
        } else {
            // Display the incorrect guess message
            printf("Incorrect guess! You have %d guesses left.\n", guesses);
        }

        // Check if the game is over
        if (guesses >= MAX_LENGTH) {
            break;
        }
    }

    // Display the final score
    printf("Congratulations! You scored %d out of %d points.\n", score, MAX_LENGTH);

    // Exit the game
    return 0;
}