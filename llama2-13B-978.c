//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 100
#define MAX_SCORE 1000

int main() {
    int score = 0;
    char name[MAX_LENGTH];
    char guess[MAX_LENGTH];
    char secret_word[MAX_LENGTH];

    printf("Welcome to the Invasive Arithmetic Game! \n");

    // Initialize the secret word
    srand(time(NULL));
    for (int i = 0; i < MAX_LENGTH; i++) {
        secret_word[i] = 'a' + (rand() % 26);
    }

    // Print the secret word
    printf("The secret word is: %s\n", secret_word);

    // Get the player's name
    printf("Please enter your name: ");
    fgets(name, MAX_LENGTH, stdin);

    // Loop until the player correctly guesses the secret word
    while (1) {
        // Get the player's guess
        printf("Please enter your guess: ");
        fgets(guess, MAX_LENGTH, stdin);

        // Check if the guess is correct
        int correct = strcmp(guess, secret_word);
        if (correct == 0) {
            break;
        }

        // If the guess is incorrect, decrease the score and print the correct letter
        score--;
        printf("Incorrect guess! The letter %c is not in the word.\n", guess[0]);

        // Print the remaining letters of the secret word
        for (int i = 1; i < MAX_LENGTH; i++) {
            printf("%c", secret_word[i]);
        }
    }

    // Print the final score
    printf("You scored %d points!\n", score);

    return 0;
}